#pragma once

#include <cstdint>
#include <filesystem>
#include <chrono>

using u8 = uint8_t;
using i8 = int8_t;
using u16 = uint16_t;
using i16 = int16_t;
using u32 = uint32_t;
using i32 = int32_t;

namespace td
{
    const i32 ERR_NO_ERROR { 0 };                       // No error occured
    const i32 ERR_ZIP_OPEN_FAILED { -1 };               // Failed to open ZIP archive
    const i32 ERR_READ_FILE_INFO { -2 };                // Failed to read file information
    const i32 ERR_FILE_WR_OPEN_FAILED { -3 };           // Failed to open file for writing
    const i32 ERR_FILE_WR_FAILED { -4 };                // Failed to write to file
    const i32 ERR_INVALID_DIR_FILEPATH { -4 };          // Invalid directory or file path
    const i32 ERR_CLOSE_NEW_FILE_IN_ZIP_FAILED { -5 };  // Failed to close new file in ZIP
    const i32 ERR_ZIP_CLOSE_FAILED { -6 };              // Failed to close ZIP archive
    
    // Operation mode for working with ZIP archives
    enum zip_operation
    {
        create_new,             // Create a new archive(overwrite if exists)
        append_to_end,          // Append to the end of an existing archive
        append_to_archive,      // Append to archive while keeping structure
    };

    // Provides functionality to compress directories into ZIP files
    class Zipper
    {
        private:
            
            // Keeps reference to the ZIP archive
            void* m_zipRef{ nullptr };

        public:
            
            // @brief Compress a directory into a ZIP archive
            // @param dirFilePath - Path to the folder to compress
            // @param destZipFilePath - Target ZIP file path
            // @param op - ZIP operation mode (create/append)
            // @param includeSubDirectories - Option to include subdirectories
            // @return Error code (0 = success)
            i32 compressDirectory(const std::filesystem::path& dirFilePath,
                                  const std::filesystem::path& destZipFilePath,
                                  zip_operation op, bool includeSubDirectories);
        
        private:

            // @brief Opens a ZIP archive for writing or appending
            // @param archivePath - Path to ZIP archive
            // @param op - ZIP operation mode (create/append)
            // @return Error code (0 = success)
            i32 openZipArchive(const std::filesystem::path& archivePath, zip_operation op);

            // @brief Closes the currently open ZIP archive
            // @return Error code (0 = success)
            i32 closeZipArchive();

            // @brief Retrieves file timestamp and attributes
            // @param filePath - Path to file
            // @param timestamp - output: file timestamp
            // @param attributes - output: file attributes
            // @return Error code (0 = success)
            i32 getFileInformation(const std::filesystem::path& filePath, time_t* timestamp, u32* attributes) const;

            // @brief Opens a file in the ZIP archive for writing
            // @param dirFilePath - Base directory file path
            // @param filePath - Path to file that will be written
            // @return Error code (0 = success)
            i32 openNewFileInZip(const std::filesystem::path& dirFilePath, const std::filesystem::path& filePath) const;

            // @brief Closes a file previously opened in the ZIP archive
            // @param filePath - File path
            // @return Error code (0 = success)
            i32 closeNewFileInZip(const std::filesystem::path& filePath) const;

            // @brief Writes a file into the ZIP archive
            // @param filePath - File to be written
            // @return Error code (0 = success)
            i32 writeFileInZip(const std::filesystem::path& filePath) const;
    };
}