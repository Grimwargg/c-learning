#include "XLSXWorksheet.hpp"
#include "XLSXWorkbook.hpp"
#include <fstream>
#include "rapidxml_print_ext.hpp"

namespace td
{
    void XLSXWorksheet::addCell(XLSXCell& cell)
    {
        if (cell.getCellType() == td::CellType::string)
        {
            // add current string in shared string table
            u32 strIndex = m_workbookRef.m_sharedStrList.addString(cell.getCellStrValue());

            // Store string index in the cell to use it in xml file
            cell.setStrIndex(strIndex);
        }

        // get cell row number
        const u32 rowNo = cell.getRowRef();

        // check if row exists
        if (m_rows.contains(rowNo))
        {
            // add cell to row. If there is a cell at that position it will be overwritten
            m_rows.at(rowNo).addCell(cell);
        }
        else
        {
            // create new row and add cell
            XLSXRow newRow{};

            newRow.addCell(cell);
            m_rows.emplace(std::make_pair(rowNo, newRow));
        }
    }

    void XLSXWorksheet::toXMLFile(const std::filesystem::path& xmlFilePath) const
    {
        if (!m_rows.empty())
        {
            std::unique_ptr<xml_document<>> doc = std::make_unique<rapidxml::xml_document<>>();

            // Allocate memory for the XML Document Prologue
            xml_node<>* doctypeNode = doc->allocate_node(node_declaration);
            doctypeNode->append_attribute(doc->allocate_attribute("version", "1.0"));
            doctypeNode->append_attribute(doc->allocate_attribute("encoding", "UTF-8"));
            doc->append_node(doctypeNode);

            // Create the root node
            xml_node<>* root = doc->allocate_node(node_element, "worksheet");
            doc->append_node(root);

            // Add URI namespaces
            this->uriToXML(doc, root);

            // Allocate memory for xml sheetData node
            xml_node<>* sheetDataNode = doc->allocate_node(node_element, "sheetData");

            for (auto& crtRow : m_rows)
            {
                crtRow.second.dataToXML(doc, sheetDataNode);
            }

            // Append 'row' node to "sheetData" worksheet node
            root->append_node(sheetDataNode);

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

    bool XLSXWorksheet::isEmpty() const
    {
        return m_rows.empty();
    }

    void XLSXWorksheet::uriToXML(std::unique_ptr<xml_document<>>& doc, xml_node<>* parentNode) const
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
}