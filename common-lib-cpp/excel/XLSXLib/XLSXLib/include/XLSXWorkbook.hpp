#pragma once

#include "XLSXWorksheet.hpp"
#include "XLSXSharedStrings.hpp"

namespace td
{
    // @brief Represents an XLSX workbook. Manages worksheets and shared strings
    class XLSXWorkbook
    {
        private:

            std::unordered_map<std::string, std::unique_ptr<XLSXWorksheet>> m_sheets{};     // Map of sheets
            XLSXSharedStrings m_sharedStrList{};        // Shared strings table used for efficent string reuse

            friend class XLSXWorksheet;                 // Allows XLSXWorksheet to access shared string table

            // @brief List of XML namespaces used in workbook documents
            static constexpr std::array<std::pair<std::string_view, std::string_view>, 9> kURIList
            { {
                {"xmlns", "http://schemas.openxmlformats.org/spreadsheetml/2006/main"},
                {"xmlns:r", "http://schemas.openxmlformats.org/officeDocument/2006/relationships"},
                {"xmlns:mc", "http://schemas.openxmlformats.org/markup-compatibility/2006"},
                {"xmlns:x15", "http://schemas.microsoft.com/office/spreadsheetml/2010/11/main"},
                {"xmlns:xr", "http://schemas.microsoft.com/office/spreadsheetml/2014/revision"},
                {"xmlns:xr6", "http://schemas.microsoft.com/office/spreadsheetml/2016/revision6"},
                {"xmlns:xr10", "http://schemas.microsoft.com/office/spreadsheetml/2016/revision10"},
                {"xmlns:xr2", "http://schemas.microsoft.com/office/spreadsheetml/2015/revision2"},
                {"mc:Ignorable", "x15 xr xr6 xr10 xr2"},
            } };

            // @brief Relationship declarations for workbook components
            static constexpr std::array<std::pair<std::string_view, std::string_view>, 1> kRelFiles
            { {
                {"sharedStrings.xml","http://schemas.openxmlformats.org/officeDocument/2006/relationships/sharedStrings"}
            } };

        public:
            
            // @brief Adds a new worksheet to the workbook
            // @param sheetName - Name of the worksheet (must be unique)
            // @return Reference to the newly created XLSXWorksheet
            XLSXWorksheet& addWorksheet(const std::string& sheetName);

            // @brief Appends namespace declarations to the XML file
            // @param doc - The XML document
            // @param parentNode - Node to which the declarations are attached
            void uriToXML(std::unique_ptr<xml_document<>>& doc, xml_node<>* parentNode) const;

            // @brief Adds all worksheets to XML under a given parent node
            // @param doc - The XML document
            // @param parentNode - Node to which worksheet will be appended
            void worksheetsToXML(std::unique_ptr<xml_document<>>& doc, xml_node<>* parentNode) const;

            // @brief Writes worksheet data to XML file
            // @param xmlFilePath - Filesystem path to output file
            void worksheetsToXMLFile(const std::filesystem::path& xmlFilePath) const;

            // @brief Writes workbook's structure and content to an XML file
            // @param xmlFilePath - Filesystem path to output file
            void toXMLFile(const std::filesystem::path& xmlFilePath) const;

            // @brief Writes relationship declarations to an XML file
            // @param xmlFilePath - Filesystem path to output file
            void relationshipsToXMLFile(const std::filesystem::path& xmlFilePath) const;

            // @brief Appends worksheet entries to the `[Content_Types].xml` structure.
            // @param doc - XML document
            // @param parentNode - Node to which content types for worksheets are appended
            void worksheetsToContentType(std::unique_ptr<xml_document<>>& doc, xml_node<>* parentNode) const;

            // @brief Writes the shared string table to an XML file
            // @param xmlFilePath - Filesystem path to output file
            void sharedStringsToXML(const std::filesystem::path& xmlFilePath) const;
    };
}