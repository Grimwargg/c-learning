#pragma once

#include <variant>
#include <string>
#include <memory>

#include "rapidxml.hpp"
#include "defines.hpp"


namespace td
{   
    using namespace rapidxml;

    // Represents the type of data a cell can contain
    enum class CellType 
    {
        undefined,              // Undefined or uninitialized cell type
        boolean,                // Boolean value
        i64,                    // 64-bit signed integer
        f64,                    // Double-precision floating point
        string,                 // String value
    };

    // @brief Represents a single cell in an XLSX spreadsheet. It can store various data types
    class XLSXCell
    {
        private:
            
            CellType m_type{CellType::undefined};                       // Type of value stored by the cell
            u32 m_sharedStrIndex{};                                     // Index of string in the shared strings table, if not inline
            std::variant<std::string, i64, f64, bool > m_value{""};     // Cell value as string, integer, float or boolean
            std::string m_reference{};                                  // Cell reference (grid position - 'A1')
            bool m_inlineStr{ false };                                  // Indicate whether the string is stored inline in the XML

        private:

            // @brief Appends the cell's value as an XML node to the given parent node in XML file
            // @param doc - The XML document to which the node belongs
            // @param cellNode - The parent XML node representing the cell
            void appendValueNode(std::unique_ptr<xml_document<>>& doc, xml_node<>* cellNode) const;

            // @brief Validates the cell reference/position (e.g., "A1", "B3")
            void validateCellRef();

        public:

            // @brief Construct a cell with a string value
            // @param reference - Cell position
            // @param value - String value
            // @param inlineStr - Whether to store the string inline
            XLSXCell(const std::string& reference, const std::string& value, bool inlineStr = false);

            // @brief Construct a cell with a C-style string value
            // @param reference - Cell position
            // @param value - String value
            // @param inlineStr - Whether to store the string inline
            XLSXCell(const std::string& reference, const char* value, bool inlineStr = false);

            // @brief Construct a cell with a 64-bit integer value
            // @param reference - Cell position
            // @param value 64 - bit integer value.
            XLSXCell(const std::string& reference, i64 value);

            // @brief Construct a cell with a 32-bit integer value
            // @param reference - Cell position
            // @param value 32 - bit integer value.
            XLSXCell(const std::string& reference, i32 value);

            // @brief Construct a cell with a 16-bit integer value
            // @param reference - Cell position
            // @param value 16 - bit integer value.
            XLSXCell(const std::string& reference, i16 value);

            // @brief Construct a cell with a 8-bit integer value
            // @param reference - Cell position
            // @param value 8 - bit integer value
            XLSXCell(const std::string& reference, i8 value);

            // @brief Construct a cell with a double-precision float value
            // @param reference - Cell position
            // @param value - Floating point value
            XLSXCell(const std::string& reference, f64 value);

            // @brief Construct a cell with a boolean value
            // @param reference - Cell position
            // @param value - Boolean value
            XLSXCell(const std::string& reference, bool value);

            // @brief Convert cell object into XML format under the given parent
            // @param doc - The XML document
            // @param parentNode - The parent node to which the cell XML is appended
            void dataToXML(std::unique_ptr<xml_document<>>& doc,xml_node<>* parentNode) const;

            // @brief Gets the numeric row index from the cell reference
            // @return The row number
            u32 getRowRef() const;

            // @brief Gets the column name from the cell reference
            // @return Column name as string (e.g., "A", "B", "AA")
            std::string getColumnRef() const;

            // @brief Returns the type of data stored in the cell
            // @return CellType representing the stored value type
            td::CellType getCellType() const;

            // @brief Gets the string representation of the cell's value
            // @return Value as a string
            std::string  getCellStrValue() const;

            // @brief Sets the shared string index for string-type cells
            // @param strIndex Index in the shared strings table
            void setStrIndex(u32 strIndex);

            // @brief Prints the cell value to the standard output
            void printValue()const;
    };
}