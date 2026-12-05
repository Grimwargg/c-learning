#pragma once

#include "XLSXPackager.hpp"

namespace td
{
    /*
     * @brief High-level interface for creating, editing, and saving XLSX documents.
     * Encapsulates workbook and packaging logic, providing simplified methods to
     * manage the lifecycle of an XLSX file.
     */
    class XLSXDoc
    {
        std::unique_ptr<XLSXPackager> m_package{ nullptr };     // Responsible for creating the XLSX package
        std::unique_ptr<XLSXWorkbook> m_workbook{ nullptr };    // Workbook containing worksheets and data
        std::filesystem::path m_filePath{};                     // Target file path for saving the XLSX file

        public:

            // @brief Provides access to the workbook object
            // @return Reference to the XLSXWorkbook
            XLSXWorkbook& getWorkBook();

            // @brief Initializes a new XLSX document and sets the file path. Prepares internal structure for adding contents
            // @param filePath - Path to the output XLSX file
            void create(const std::filesystem::path& filePath);

            // @brief Finalizes the document and releases resources
            // @brief Should be called after saving of when the document is no longer needed
            void close();

            // @brief Saves the document to the system as an XLSX file
            // @brief Triggers the packaging process and writes all necessary XML files
            void save();
    };
}