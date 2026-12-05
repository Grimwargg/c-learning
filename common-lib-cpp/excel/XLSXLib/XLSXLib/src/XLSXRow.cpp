#include "XLSXRow.hpp"

namespace td
{
    void XLSXRow::addCell(const XLSXCell& cell)
    {
        // Get cell column 
        std::string cellColumnRef = cell.getColumnRef();

        // Add cell in map
        m_cells.insert(std::make_pair(cellColumnRef, cell));
    }

    void XLSXRow::dataToXML(std::unique_ptr<xml_document<>>& doc, xml_node<>* parentNode) const
    {
        // check if map contains any cell
        if (!m_cells.empty())
        {
            // Allocate memory for xml row node
            xml_node<>* rowNode = doc->allocate_node(node_element, "row");
            
            bool isRowNoSet{false};
            std::string rowNo{};

            for (auto& crtCell : m_cells)
            {
                if (!isRowNoSet)
                {
                    rowNo = std::to_string(crtCell.second.getRowRef());
                    const char* rowNoValue = doc->allocate_string(rowNo.c_str());
                    rowNode->append_attribute(doc->allocate_attribute("r", rowNoValue));

                    isRowNoSet = true;
                }
                crtCell.second.dataToXML(doc, rowNode);
            }

            // Append 'row' node to "sheetData" parent node
            parentNode->append_node(rowNode);
        }
    }
}