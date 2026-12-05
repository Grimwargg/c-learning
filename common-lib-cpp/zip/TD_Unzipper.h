#pragma once

#include <filesystem>
#include <cstdint>
#include <utility>
#include <vector>
#include <string>

using u8 = uint8_t;
using i8 = int8_t;
using u16 = uint16_t;
using i16 = int16_t;
using u32 = uint32_t;
using i32 = int32_t;

namespace fs = std::filesystem;

struct td_zlib_time
{
    u16 tm_sec;            /* seconds after the minute - [0,59] */
    u16 tm_min;            /* minutes after the hour - [0,59] */
    u16 tm_hour;           /* hours since midnight - [0,23] */
    u16 tm_mday;           /* day of the month - [1,31] */
    u16 tm_mon;            /* months since January - [0,11] */
    u16 tm_year;           /* years - [1980..2044] */
};

struct TD_zlibFileInfo
{
    u32 version;              /* version made by                 2 bytes */
    u32 version_needed;       /* version needed to extract       2 bytes */
    u32 flag;                 /* general purpose bit flag        2 bytes */
    u32 compression_method;   /* compression method              2 bytes */
    u32 dosDate;              /* last mod file date in Dos fmt   4 bytes */
    u32 crc;                  /* crc-32                          4 bytes */
    u32 compressed_size;      /* compressed size                 4 bytes */
    u32 uncompressed_size;    /* uncompressed size               4 bytes */
    u32 size_filename;        /* filename length                 2 bytes */
    u32 size_file_extra;      /* extra field length              2 bytes */
    u32 size_file_comment;    /* file comment length             2 bytes */

    u32 disk_num_start;       /* disk number start               2 bytes */
    u32 internal_fa;          /* internal file attributes        2 bytes */
    u32 external_fa;          /* external file attributes        4 bytes */

    td_zlib_time tmu_date;
};



typedef struct td_zlib_global_info
{
    u32 number_entry;         /* total number of entries in
                       the central dir on this disk */
    u32 size_comment;         /* size of the global comment of the zipfile */
} td_zlib_global_info;


class TD_Unzipper
{
private:
    void* m_zlibFile;
    std::string m_strFilePath{};
    fs::path m_zipFilePath{};
    bool m_fileOpened{};

    int locateFile(std::string name);
    std::tuple<int, std::string, TD_zlibFileInfo> getCurrentFileInfo();
    std::pair<int, std::string> getCurrentFileName();
    int openCurrentFile(const std::string& password = "");
    int writeCompressedFileToDisk(const fs::path& path, bool overwrite = false);
    int closeCurrentFile();

public:
	explicit TD_Unzipper(const fs::path& filePath);
	~TD_Unzipper(); 
    //Valid for all methods: first value returned is always error code (0 for no error);
    
    //Opens the zipfile. Must be called before all other methods!
    int openFile();
    //Returns the number of files inside zip
    std::pair<int, u32> getNumberOfFiles();
    
    //Returns a vector of strings containing all the file names inside zip file
    std::pair<int, std::vector<std::string>> enumerateFileNames();
    //Returns a vector of pairs containing infos about each file inside zip
    std::pair<int, std::vector<std::pair<std::string, TD_zlibFileInfo>>> enumerateFileContents();
    //extracts selected file identified by "internalName" in the "targetPath"
    int extract(const fs::path& targetPath, const std::string& internalName, const std::string& password, bool overwrite = false); 
    int extract(const fs::path& targetPath, const std::string& internalName, bool overwrite = false); 
    
};

//extracts all files inside zip file in the target path
std::pair<int, std::vector<fs::path>> extractZipFile(const fs::path& zipFilePath, const fs::path& targetDirectory, bool returnExtractedPaths = false);



