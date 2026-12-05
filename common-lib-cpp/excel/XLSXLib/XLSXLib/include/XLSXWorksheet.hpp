#pragma once

#include "XLSXRow.hpp"
#include <map>
#include <array>
#include <string_view>
#include <filesystem>

namespace td
{
    /*
     * @brief Represents a worksheet (sheet) in an XLSX spreadsheet document.
     *
     * Manages a collection of rows and their cells, and handles XML serialization
     * for spreadsheet structure, namespaces, and contents.
     */
    class XLSXWorksheet
    {
        private:

            friend class XLSXWorkbook;            // Allows XLSXWorkbook to access private members and create worksheet instances
            std::map<u32, XLSXRow> m_rows{};      // Map of XLSXRow objects
            XLSXWorkbook& m_workbookRef;          // Reference to the parent workbook, used for shared string access

            // @brief List of XML namespaces required by the spreadsheet schema
            static constexpr std::array<std::pair<std::string_view, std::string_view>,8> kURIList
            {{
                {"xmlns", "http://schemas.openxmlformats.org/spreadsheetml/2006/main"},
                {"xmlns:mc", "http://schemas.openxmlformats.org/markup-compatibility/2006"},
                {"xmlns:r", "http://schemas.openxmlformats.org/officeDocument/2006/relationships"},
                {"xmlns:x14ac", "http://schemas.microsoft.com/office/spreadsheetml/2009/9/ac"},
                {"xmlns:xr", "http://schemas.microsoft.com/office/spreadsheetml/2014/revision"},
                {"xmlns:xr2", "http://schemas.microsoft.com/office/spreadsheetml/2015/revision2"},
                {"xmlns:xr3", "http://schemas.microsoft.com/office/spreadsheetml/2016/revision3"},
                {"mc:Ignorable", "x14ac xr xr2 xr3"},
            }};

            // @brief Private constructor for use only by the XLSXWorkbook
            // @param workbook - Reference to the parent XLSXWorkbook
            XLSXWorksheet(td::XLSXWorkbook& workbook)
                : m_workbookRef { workbook }
            {}

            // @brief Writes required namespace declarations into the XML document
            // @param doc - The XML document being constructed
            // @param parentNode - The node to which the namespaces will be added
            void uriToXML(std::unique_ptr<xml_document<>>& doc, xml_node<>* parentNode) const;

        public:

            // @brief Adds a cell to the worksheet. Automatically places the cell into the correct position based on its reference
            // @param cell - Reference to the XLSXCell to add
            void addCell(XLSXCell& cell);

            // @brief Convert XLSXWorksheet object contents to the XML file
            // @param xmlFilePath - Filesystem path where the XML will be written
            void toXMLFile(const std::filesystem::path& xmlFilePath) const;

            // @brief Checks if the worksheet contains any cells
            // @return true if there are no cells in the worksheet, false otherwise
            bool isEmpty() const;
    };
}