#pragma once

#include <vector>
#include <string>
#include <unordered_map>
#include <filesystem>

#include "rapidxml.hpp"
#include "defines.hpp"

namespace td
{
    /*
     * @brief Manages the shared strings table for an XLSXWorkbook.
     * Shared strings are used to reduce file size by storing unique string values
     * in a central table and referencing them by index from cells.
     */
    class XLSXSharedStrings
    {
        private:

            std::vector <std::string> m_strList{};                  // Stores all unique string values used in the Excel file
            std::unordered_map<i32, i32> m_strTrackerList{};        // Tracks the reference count of strings by index
            std::vector<i32> m_freeIndexList{};                     // List of available (freed) indices for reuse
                    
        public:

            // @brief Adds a string to the shared string table.
            // @brief If the string already exists, its reference count is incremented.
            // @brief If it's new, it is added and its index is returned.
            // @param strValue - The string to add.
            // @return Index of the string in the shared string table.
            i32 addString(const std::string& strValue);

            // @brief Removes a string reference by index
            // @brief Decrements the reference count and marks the index for reuse if the count reaches zero
            // @param strIndex - The index of the string to remove
            void removeString(i32 strIndex);

            // @brief Prints the current list of shared strings
            void printStringList() const;

            // @brief Appends the shared string table as XML to parentNode
            // @param doc - XML document
            // @param parentNode - The node under which the shared strings will be added
            void dataToXML(std::unique_ptr<rapidxml::xml_document<>>& doc, rapidxml::xml_node<>* parentNode) const;

            // @brief Writes the shared string table to final XML file
            // @param xmlFilePath - Filesystem path to output file
            void toXMLFile(const std::filesystem::path& xmlFilePath) const;
    };
}