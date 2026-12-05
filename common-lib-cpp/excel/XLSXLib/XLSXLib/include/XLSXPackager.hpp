#pragma once
#include <filesystem>
#include "XLSXWorkbook.hpp"

namespace td
{
    /**
     * @brief Handles packaging of an XLSX workbook into a valid OpenXML structure.
     * This class is responsible for generating the required directory hierarchy,
     * content types, and relationship files, and preparing the workbook for output as
     * a complete `.xlsx` package.
     */
    class XLSXPackager
    {
        private:

            std::filesystem::path m_tempDirPath{};      // Path to the temporary directory where package files are assembled
            const td::XLSXWorkbook& m_workbook{};       // Reference to the XLSX workbook being packaged

        public:   

            // @brief Constructs the packager object for a given workbook
            // @param workbook - Reference to the XLSXWorkbook to package
            XLSXPackager(const td::XLSXWorkbook& workbook);

            // @brief Initiates creation of the XLSX package
            // @brief Builds the required folder structure
            void createPackage();

            // @brief Returns the path to the generated XLSX package
            // @return Reference to the path of the temporary directory where package content is written
            const std::filesystem::path& getPackagePath() const;
        
        private:

            // @brief Creates the required folder structure and intermediate files for the package
            // @param packageDir - Root directory for the package structure
            void createPackageHierarchy(const std::filesystem::path& packageDir) const;

            // @brief Generates the [Content_Types].xml file
            void writeContentTypeFile() const;

            // @brief Generates the root `_rels/.rels` file
            // @brief Declares top-level relationships for the XLSX package (linking workbook part)
            void writeRootRelationshipsFile() const;
    };
}