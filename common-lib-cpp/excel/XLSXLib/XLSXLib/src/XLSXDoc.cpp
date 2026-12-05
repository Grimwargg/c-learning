#include "XLSXDoc.hpp"
#include "tdZipper.hpp"
#include <stdexcept>
#include <memory>
#include <iostream>
namespace td
{
    XLSXWorkbook& XLSXDoc::getWorkBook()
    {
        if (m_workbook)
        {
            return *m_workbook;
        }
        else
        {
            throw std::runtime_error("Workbook is not initialized. Call XLSXDoc::create() method before accessing it!");
        }
    }


    void XLSXDoc::create(const std::filesystem::path& filePath)
    {
        if (filePath.empty())
        {
            throw std::invalid_argument("filePath is empty!");
        }
        else
        {
            m_filePath = filePath;

            // Create m_workbook object
            m_workbook = std::make_unique<XLSXWorkbook>();
        }
    }

    void XLSXDoc::close()
    {
        m_filePath.clear();     // Clear filePath
        m_package.reset();      // deletes the XLSXPackage object
        m_workbook.reset();     // deletes the XLSXWorkbook object
    }

    void XLSXDoc::save()
    {
        if (m_workbook)
        {
            m_package = std::make_unique<XLSXPackager>(*m_workbook);
            m_package->createPackage();

            std::unique_ptr<Zipper> zipArchive = std::make_unique<Zipper>();

            zipArchive->compressDirectory(m_package->getPackagePath(), m_filePath, td::zip_operation::create_new, true);

            std::filesystem::path finalPath = m_filePath;
            finalPath.replace_extension(".xlsx");
            std::filesystem::rename(m_filePath, finalPath);

            std::filesystem::remove_all(m_package->getPackagePath());
        }
    }
}