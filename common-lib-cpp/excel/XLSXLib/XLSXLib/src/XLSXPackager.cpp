#include <filesystem>
#include <fstream>
#include <iomanip>
#include "XLSXPackager.hpp"
#include "TD_File.h"
#include "TD_String.h"
#include "rapidxml.hpp"
#include "rapidxml_print_ext.hpp"

namespace td
{
    XLSXPackager::XLSXPackager(const td::XLSXWorkbook& workbook)
        : m_workbook(workbook)
    {
        //m_workbook = workbook;

        // Retrieve the temporary directory path
        m_tempDirPath = std::filesystem::temp_directory_path();

        // Concatenate additional folders
        m_tempDirPath /= "Aumovio/Excel Package";
       
        tdfile::createFolderIfMissing(m_tempDirPath);

    }

    /*XLSXPackager::~XLSXPackager()
    {
        delete m_workbook;
    }*/

    void XLSXPackager::createPackage()
    {
        // generates unique path and concatenate to the temp directory
        m_tempDirPath = m_tempDirPath / tdstr::generateGUID();

        // create unique folder
        tdfile::createFolderIfMissing(m_tempDirPath);
        this->createPackageHierarchy(m_tempDirPath);

        // write content type file
        this->writeContentTypeFile();

        // write package root relationships file
        this->writeRootRelationshipsFile();

        // write workbook files
        std::filesystem::path filePath{};

        filePath = m_tempDirPath / "xl/_rels" / "workbook.xml.rels";
        //m_workbook->relationshipsToXMLFile(filePath);
        m_workbook.relationshipsToXMLFile(filePath);

        filePath = m_tempDirPath / "xl" / "workbook.xml";
        //m_workbook->toXMLFile(filePath);
        m_workbook.toXMLFile(filePath);

        // write worksheet files
        filePath = m_tempDirPath / "xl/worksheets";
        //m_workbook->worksheetsToXMLFile(filePath);
        m_workbook.worksheetsToXMLFile(filePath);
        
        // write shareStrings file
        filePath = m_tempDirPath / "xl" / "sharedStrings.xml";
        //m_workbook->sharedStringsToXML(filePath);
        m_workbook.sharedStringsToXML(filePath);
    }

    const std::filesystem::path& XLSXPackager::getPackagePath() const
    {
        return m_tempDirPath;
    }

    void XLSXPackager::createPackageHierarchy(const std::filesystem::path& packageDir) const
    {
        std::filesystem::path tempPath{ packageDir };

        tempPath = tempPath / "_rels";
        tdfile::createFolderIfMissing(tempPath);

        tempPath = packageDir / "xl";
        tdfile::createFolderIfMissing(tempPath);

        tempPath = packageDir / "xl" / "_rels";
        tdfile::createFolderIfMissing(tempPath);

        tempPath = packageDir / "xl" / "worksheets";
        tdfile::createFolderIfMissing(tempPath);
    }

    void XLSXPackager::writeContentTypeFile() const
    {
        using namespace rapidxml;

        std::unique_ptr<xml_document<>> doc = std::make_unique<rapidxml::xml_document<>>();

        // Allocate memory for the XML Document Prologue
        xml_node<>* doctypeNode = doc->allocate_node(node_declaration);
        doctypeNode->append_attribute(doc->allocate_attribute("version", "1.0"));
        doctypeNode->append_attribute(doc->allocate_attribute("encoding", "UTF-8"));
        doc->append_node(doctypeNode);

        // Create the root node
        xml_node<>* root = doc->allocate_node(node_element, "Types");
        root->append_attribute(doc->allocate_attribute("xmlns", "http://schemas.openxmlformats.org/package/2006/content-types"));
        doc->append_node(root);
        
        // Allocate memory for <Default> node
        xml_node<>* defNode = doc->allocate_node(node_element, "Default");
        defNode->append_attribute(doc->allocate_attribute("Extension", "rels"));
        defNode->append_attribute(doc->allocate_attribute("ContentType", "application/vnd.openxmlformats-package.relationships+xml"));

        root->append_node(defNode);

        // Allocate memory for <Default> node
        xml_node<>* overrideNode = doc->allocate_node(node_element, "Override");
        overrideNode->append_attribute(doc->allocate_attribute("PartName", "/xl/workbook.xml"));
        overrideNode->append_attribute(doc->allocate_attribute("ContentType", "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet.main+xml"));

        root->append_node(overrideNode);

        /*if (m_workbook)
        {
            m_workbook->worksheetsToContentType(doc, root);
        }*/

        m_workbook.worksheetsToContentType(doc, root);
        
        std::filesystem::path filePath{};
        filePath = m_tempDirPath / "[Content_Types].xml";

        std::ofstream xmlFile {filePath};

        if (xmlFile.is_open())
        {
            xmlFile << *doc;
            xmlFile.close();
            doc->clear();   // free memory allocated
        }
        else
        {
            doc->clear();   // free memory allocated
            throw std::runtime_error("Failed to open file [Content_Types].xml ");
        }
    }
    void XLSXPackager::writeRootRelationshipsFile() const
    {
        using namespace rapidxml;

        std::unique_ptr<xml_document<>> doc = std::make_unique<rapidxml::xml_document<>>();

        // Allocate memory for the XML Document Prologue
        xml_node<>* doctypeNode = doc->allocate_node(node_declaration);
        doctypeNode->append_attribute(doc->allocate_attribute("version", "1.0"));
        doctypeNode->append_attribute(doc->allocate_attribute("encoding", "UTF-8"));
        doc->append_node(doctypeNode);

        // Create the root node
        xml_node<>* root = doc->allocate_node(node_element, "Relationships");
        root->append_attribute(doc->allocate_attribute("xmlns", "http://schemas.openxmlformats.org/package/2006/relationships"));
        doc->append_node(root);

        // Allocate memory for <Relationship> node
        xml_node<>* relNode = doc->allocate_node(node_element, "Relationship");
        relNode->append_attribute(doc->allocate_attribute("Id", "rId1"));
        relNode->append_attribute(doc->allocate_attribute("Type", "http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument"));
        relNode->append_attribute(doc->allocate_attribute("Target", "xl/workbook.xml"));

        root->append_node(relNode);

        std::filesystem::path filePath{};
        filePath = m_tempDirPath / "_rels" / ".rels";

        std::ofstream xmlFile{ filePath };

        if (xmlFile.is_open())
        {
            xmlFile << *doc;
            xmlFile.close();
            doc->clear();   // free memory allocated
        }
        else
        {
            doc->clear();   // free memory allocated
            throw std::runtime_error("Failed to open file: " + filePath.string());
        }
    }
}