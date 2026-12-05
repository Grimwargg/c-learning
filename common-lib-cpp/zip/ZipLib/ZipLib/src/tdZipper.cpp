#include "tdZipper.hpp"
#include "zip.h"
#include <fstream>
#include <algorithm>
#include "TD_File.h"

namespace td
{
    i32 Zipper::openZipArchive(const std::filesystem::path& archivePath, zip_operation op)
    {
        void* ret{ nullptr };

        ret = zipOpen2(archivePath.string().c_str(), op, nullptr, nullptr);
        if (ret)
        {
            m_zipRef = ret;
            return ERR_NO_ERROR;
        }
        else return ERR_ZIP_OPEN_FAILED;
    }

    i32 Zipper::closeZipArchive()
    {
        if (m_zipRef)
        {
            zipClose(m_zipRef, nullptr);
            m_zipRef = nullptr;

            return ERR_NO_ERROR;
        }

        else return ERR_ZIP_OPEN_FAILED;
    }

    i32 Zipper::compressDirectory(const std::filesystem::path& dirFilePath, const std::filesystem::path& destZipFilePath, 
                                  zip_operation op, bool includeSubDirectories)
    {
        // Check if dirFilePath is a directory
        bool isDir = std::filesystem::is_directory(dirFilePath);

        // Check if directory exists and is actually a directory
        if (tdfile::fileExists(dirFilePath).second && isDir)
        {  
            std::vector <std::filesystem::path> files{};
            i32 option{};

            // Convert the input directory path to a Unix-style string
            std::string dirFilePathStr = dirFilePath.generic_string();
            std::replace(dirFilePathStr.begin(), dirFilePathStr.end(), '\\', '/');

            // store destination zip file path which will be handled
            std::string tempZipFilePath = destZipFilePath.generic_string();

            // If the destination zip file path doesn't already exist, automatically build one
            if (destZipFilePath.empty())
            {
                // Check if directory path ends with '/' and removes it
                if (dirFilePathStr.back() == '/')
                {
                    dirFilePathStr.pop_back();                    
                }

                // Extract the folder name (last component from directory path) and parent path
                std::string folderName = std::filesystem::path(dirFilePathStr).filename().string();
                std::string parentPath = std::filesystem::path(dirFilePathStr).parent_path().string();

                // Create a new zip file path by appending folder name and ".zip"
                tempZipFilePath = parentPath + '/' + folderName + ".zip";
            }

            // Set option flag to include or not subdirectories
            option = includeSubDirectories ? 0 : 1;

            // Get the list of files to be added in the zip
            files = tdfile::listFolderContentsRecursive(dirFilePath, option).second;

            // Open the zip archive for writing
            this->openZipArchive(std::filesystem::path(tempZipFilePath), op);

            // Loop through each file and write it into the zip archive
            for (const auto& file : files)
            {
                bool isDir = std::filesystem::is_directory(file);

                // Create new file entry
                this->openNewFileInZip(std::filesystem::path(dirFilePathStr), file);

                // Write file content if it's not a directory
                if (!isDir)
                {
                    this->writeFileInZip(file);
                }

                // Close the current file entry
                this->closeNewFileInZip(file);
            }

            // Close the zip archive
            this->closeZipArchive();

            return ERR_NO_ERROR;
        }
        else
        {   
            // If directory is invalid or doesn't exists
            return ERR_INVALID_DIR_FILEPATH;
        }
    }

    i32 Zipper::getFileInformation(const std::filesystem::path& filePath, time_t* timestamp, u32* attributes) const
    {
        // Get file informations
        struct stat fileInfo {};
        i32 ret = stat(filePath.string().c_str(), &fileInfo);

        if (ret == 0)
        {
            // get last modification time of file (time is relative to 1900 year)
            *timestamp = fileInfo.st_mtime;

            // get file attributes

            bool isDir = std::filesystem::is_directory(filePath);

            // set directory flag or regular file flag according to the file
            *attributes = (isDir ? 0x10 : 0x20) << 24;

            // get UNIX permissions and set in mid-high bytes
            *attributes |= (fileInfo.st_mode & 0x1FF) << 16;

            return ERR_NO_ERROR;
        }
        else return ERR_READ_FILE_INFO;
    }

    i32 Zipper::openNewFileInZip(const std::filesystem::path& dirFilePath, const std::filesystem::path& filePath) const
    {
        zip_fileinfo zipFileInfo = {};
        time_t fileTimestamp{};
        u32 fileAttributes{};

        i32 status = this->getFileInformation(filePath, &fileTimestamp, &fileAttributes);

        if (status == ERR_NO_ERROR)
        {
            std::tm dateTimeInfo;

            // convert file timestamp to a calendar style time
            gmtime_s(&dateTimeInfo, &fileTimestamp);

            zipFileInfo.tmz_date.tm_sec = dateTimeInfo.tm_sec;
            zipFileInfo.tmz_date.tm_min = dateTimeInfo.tm_min;
            zipFileInfo.tmz_date.tm_hour = dateTimeInfo.tm_hour;
            zipFileInfo.tmz_date.tm_mday = dateTimeInfo.tm_mday;
            zipFileInfo.tmz_date.tm_mon = dateTimeInfo.tm_mon + 1;
            zipFileInfo.tmz_date.tm_year = dateTimeInfo.tm_year + 1900;

            bool isDir = std::filesystem::is_directory(filePath);

            // Convert filePath to string with forward slashes needed for zip file path
            std::string zipFilePath = std::filesystem::relative(filePath, dirFilePath).generic_string();

            if (isDir)
            {
                // be sure that filePath is not empty and if does not ends with an '/'. Add '/' if not
                if (!zipFilePath.empty() && zipFilePath.back() != '/')
                    zipFilePath += '/';

                zipOpenNewFileInZip3(m_zipRef, zipFilePath.c_str(), &zipFileInfo,
                                     nullptr, 0, nullptr, 0, nullptr,
                                     0, 0, 0, 0, 0, 0, nullptr, 0);
            }
            else
            {
                // regular file
                zipOpenNewFileInZip3(m_zipRef, zipFilePath.c_str(), &zipFileInfo,
                                     nullptr, 0, nullptr, 0, nullptr,
                                     Z_DEFLATED, Z_DEFAULT_COMPRESSION,
                                     0, -MAX_WBITS, DEF_MEM_LEVEL, Z_DEFAULT_STRATEGY,
                                     nullptr, 0);
            }

            return ERR_NO_ERROR;
        }

        else return status;
    }

    i32 Zipper::closeNewFileInZip(const std::filesystem::path& filePath) const
    {
        i32 status = zipCloseFileInZipRaw(m_zipRef, 0, 0);

        if (status != 0) return ERR_CLOSE_NEW_FILE_IN_ZIP_FAILED;
        else return ERR_NO_ERROR;
    }

    i32 Zipper::writeFileInZip(const std::filesystem::path& filePath) const
    {
        // Define a buffer size of 100000 bytes to read the file in chunks 
        const size_t bufferSize = 100000;

        // Allocate buffer of the size above
        std::vector<char> buffer(bufferSize);

        // Open input file in binary mode
        std::ifstream fileIn(filePath, std::ios::binary);

        // Check if file was successfully opened
        if (!fileIn.is_open()) return ERR_FILE_WR_OPEN_FAILED;

        // Read the file in chunks using the buffer and write data in zip file
        while (fileIn)
        {
            // Read data up to bufferSize
            fileIn.read(buffer.data(), bufferSize);

            // Get the actual number of bytes read
            std::streamsize bytesRead = fileIn.gcount();

            // check if there are available bytes read
            if (bytesRead > 0)
            {
                // write bytes in zip file
                i32 status = zipWriteInFileInZip(m_zipRef, buffer.data(), static_cast<unsigned int>(bytesRead));

                if (status != ZIP_OK) return ERR_FILE_WR_FAILED;
            }
        }

        fileIn.close();

        return ERR_NO_ERROR;
    }
}