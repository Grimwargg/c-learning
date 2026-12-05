#pragma once

#include <unordered_map>
#include <string>
#include <map>
#include "XLSXCell.hpp"

namespace td
{
    using namespace rapidxml;

    // @brief Represents a single row in an XLSX spreadsheet
    // @brief Manages a collection of cells identified by their column references
    class XLSXRow
    {
        private:

            std::map<std::string, XLSXCell> m_cells{};      // Map of cells

        public:

            // @brief Adds a cell to the row. If a cell with the same reference already exists, it will be overwritten
            // @param cell - The XLSXCell object to add to the row
            void addCell(const XLSXCell& cell);

            // @brief Convert the entire row to XML format
            // @brief Appends each cell's XML representation as a child of the given parent node
            // @param doc - The XML document
            // @param parentNode - The parent node to which the row's XML will be appended
            void dataToXML(std::unique_ptr<xml_document<>>& doc, xml_node<>* parentNode) const;
    };
}