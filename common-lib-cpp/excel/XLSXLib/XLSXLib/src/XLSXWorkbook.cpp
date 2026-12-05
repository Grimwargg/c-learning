#include <fstream>
#include "XLSXWorkbook.hpp"
#include "rapidxml_print_ext.hpp"
#include <algorithm>
#include <memory>

namespace td
{
    XLSXWorksheet& XLSXWorkbook::addWorksheet(const std::string& sheetName)
    {
        if (m_sheets.contains(sheetName))
        {
            throw std::runtime_error("Sheet '" + sheetName + "' already exists!");
        }

        // add new sheet in sheets map and pass workbook reference
        auto worksheet = std::unique_ptr<XLSXWorksheet>(new XLSXWorksheet(*this));
        XLSXWorksheet& ref = *worksheet;
        auto reply = m_sheets.emplace(sheetName, std::move(worksheet));

        // return reference to the newly inserted sheet 
        //return reply.first->second;
        return ref;
    }


    void XLSXWorkbook::uriToXML(std::unique_ptr<xml_document<>>& doc, xml_node<>* parentNode) const
    {
        for (const auto& [attrName, attrValue] : kURIList)
        {
            // Allocate memory for attribute
            xml_attribute<>* attrURI = doc->allocate_attribute(attrName.data());

            // Allocate memory for attribute string value in document memory pool
            char* value = doc->allocate_string(attrValue.data());

            // Set attribute value
            attrURI->value(value);

            // Add current attribute to the <worksheet> element
            parentNode->append_attribute(attrURI);

        }
    }

    void XLSXWorkbook::worksheetsToXML(std::unique_ptr<xml_document<>>& doc, xml_node<>* parentNode) const
    {
        if (!m_sheets.empty())
        {
            // Allocate memory for <sheets> node
            xml_node<>* sheetsNode = doc->allocate_node(node_element, "sheets");

            // Append <sheets> node to <workbook> node
            parentNode->append_node(sheetsNode);

            i32 sheetID{1};
            std::string sheetIDStr{};

            for (const auto& sheet : m_sheets)
            {
                if (!sheet.second->isEmpty())
                {
                    // Allocate memory for <sheet> node
                    xml_node<>* sheetNode = doc->allocate_node(node_element, "sheet");
                    sheetNode->append_attribute(doc->allocate_attribute("name", sheet.first.c_str()));

                    sheetIDStr = std::to_string(sheetID);

                    // Allocate memory for sheetIDStr in document memory pool
                    const char* sheetIDValue = doc->allocate_string(sheetIDStr.c_str());
                    sheetNode->append_attribute(doc->allocate_attribute("sheetId", sheetIDValue));

                    // Allocate memory for relative sheetIDRel in document memory pool
                    sheetIDStr = "rId" + sheetIDStr;
                    const char* sheetIDRel = doc->allocate_string(sheetIDStr.c_str());
                    sheetNode->append_attribute(doc->allocate_attribute("r:id", sheetIDRel));

                    // Append current <sheet> node to <sheets>
                    sheetsNode->append_node(sheetNode);

                    sheetID++;
                }                
            }
        }        
    }

    void XLSXWorkbook::worksheetsToXMLFile(const std::filesystem::path& xmlFilePath) const
    {
        if (!m_sheets.empty())
        {
            u32 sheetID{ 1 };
            for (const auto& sheet : m_sheets)
            {
                sheet.second->toXMLFile(xmlFilePath / ("sheet" + std::to_string(sheetID) + ".xml"));
                sheetID++;
            }
        }
    }

    void XLSXWorkbook::toXMLFile(const std::filesystem::path& xmlFilePath) const
    {
        if (!m_sheets.empty())
        {
            std::unique_ptr<xml_document<>> doc = std::make_unique<rapidxml::xml_document<>>();

            // Allocate memory for the XML Document Prologue
            xml_node<>* doctypeNode = doc->allocate_node(node_declaration);
            doctypeNode->append_attribute(doc->allocate_attribute("version", "1.0"));
            doctypeNode->append_attribute(doc->allocate_attribute("encoding", "UTF-8"));
            doc->append_node(doctypeNode);

            // Create the root node
            xml_node<>* root = doc->allocate_node(node_element, "workbook");
            doc->append_node(root);

            // Add URI namespaces
            this->uriToXML(doc, root);

            // Add sheets to xml file
            this->worksheetsToXML(doc, root);

            std::ofstream xmlFile{ xmlFilePath };

            if (xmlFile.is_open())
            {
                xmlFile << *doc;
                xmlFile.close();
                doc->clear();   // free memory allocated
            }
            else
            {
                doc->clear();   // free memory allocated
                throw std::runtime_error("Failed to open file: " + xmlFilePath.string());
            }
        }
    }

    void XLSXWorkbook::relationshipsToXMLFile(const std::filesystem::path& xmlFilePath) const
    {
        if (!m_sheets.empty())
        {
            std::unique_ptr<xml_document<>> doc = std::make_unique<rapidxml::xml_document<>>();

            // Allocate memory for the XML Document Prologue
            xml_node<>* doctypeNode = doc->allocate_node(node_declaration);
            doctypeNode->append_attribute(doc->allocate_attribute("version", "1.0"));
            doctypeNode->append_attribute(doc->allocate_attribute("encoding", "UTF-8"));
            doc->append_node(doctypeNode);

            // Create the root node
            xml_node<>* root = doc->allocate_node(node_element, "Relationships");
            doc->append_node(root);

            root->append_attribute(doc->allocate_attribute("xmlns", "http://schemas.openxmlformats.org/package/2006/relationships"));

            i32 relID{ 1 };
            std::string relIDStr{};
            std::string sheetName{};

            for (const auto& sheet : m_sheets)
            {
                if (!sheet.second->isEmpty())
                {
                    // Allocate memory for <Relationship> node
                    xml_node<>* relNode = doc->allocate_node(node_element, "Relationship");

                    relIDStr = "rId" + std::to_string(relID);

                    // Allocate memory for relIDStr in document memory pool
                    const char* relIDValue = doc->allocate_string(relIDStr.c_str());
                    relNode->append_attribute(doc->allocate_attribute("Id", relIDValue));

                    relNode->append_attribute(doc->allocate_attribute("Type", "http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet"));

                    sheetName = "worksheets/sheet" + std::to_string(relID) + ".xml";
                    // Allocate memory for sheetName in document memory pool
                    const char* sheetNameValue = doc->allocate_string(sheetName.c_str());
                    relNode->append_attribute(doc->allocate_attribute("Target", sheetNameValue));

                    root->append_node(relNode);

                    relID++;
                }                
            }

            for (const auto& [target, type] : kRelFiles)
            {
                
                // Allocate memory for <Relationship> node
                xml_node<>* relNode = doc->allocate_node(node_element, "Relationship");

                relIDStr = "rId" + std::to_string(relID);

                // Allocate memory for relIDStr in document memory pool
                const char* relIDValue = doc->allocate_string(relIDStr.c_str());
                relNode->append_attribute(doc->allocate_attribute("Id", relIDValue));

                relNode->append_attribute(doc->allocate_attribute("Type", type.data()));
                relNode->append_attribute(doc->allocate_attribute("Target", target.data()));

                root->append_node(relNode);

                relID++;
            }

            std::ofstream xmlFile{ xmlFilePath };

            if (xmlFile.is_open())
            {
                xmlFile << *doc;
                xmlFile.close();
                doc->clear();   // free memory allocated
            }
            else
            {
                doc->clear();   // free memory allocated
                throw std::runtime_error("Failed to open file: " + xmlFilePath.string());
            }
        }
    }
    void XLSXWorkbook::worksheetsToContentType(std::unique_ptr<xml_document<>>& doc, xml_node<>* parentNode) const
    {
        if (!m_sheets.empty())
        {
            i32 sheetID{ 1 };
            std::string attrName{};

            for (const auto& sheet : m_sheets)
            {
                if (!sheet.second->isEmpty())
                {
                    // Allocate memory for <Override> node
                    xml_node<>* overrideNode = doc->allocate_node(node_element, "Override");

                    attrName = "/xl/worksheets/sheet" + std::to_string(sheetID) + ".xml";

                    // Allocate memory for attrName value in document memory pool
                    const char* attrValue = doc->allocate_string(attrName.c_str());

                    overrideNode->append_attribute(doc->allocate_attribute("PartName", attrValue));
                    overrideNode->append_attribute(doc->allocate_attribute("ContentType",
                        "application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml"));

                    parentNode->append_node(overrideNode);
                    sheetID++;
                }                
            }


            for (const auto& [partName, type] : kRelFiles)
            {
                // Allocate memory for <Override> node
                xml_node<>* overrideNode = doc->allocate_node(node_element, "Override");

                attrName = "/xl/" + static_cast<std::string>(partName);

                // Allocate memory for attrName value in document memory pool
                const char* attrValue = doc->allocate_string(attrName.c_str());

                overrideNode->append_attribute(doc->allocate_attribute("PartName", attrValue));

                attrName = partName;
                std::replace(attrName.begin(), attrName.end(), '.', '+');
                attrName = "application/vnd.openxmlformats-officedocument.spreadsheetml." + attrName;

                // Allocate memory for attrName value in document memory pool
                const char* attrValue2 = doc->allocate_string(attrName.c_str());
                overrideNode->append_attribute(doc->allocate_attribute("ContentType",attrValue2));

                parentNode->append_node(overrideNode);
            }
        }
    }
    void XLSXWorkbook::sharedStringsToXML(const std::filesystem::path& xmlFilePath) const
    {
        m_sharedStrList.toXMLFile(xmlFilePath);
    }

}