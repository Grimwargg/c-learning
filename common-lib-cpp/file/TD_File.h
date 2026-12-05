#pragma once
#include "../error/TD_Error.h"
#include <string>
#include <utility>
#include <vector>
#include <filesystem>


namespace tdfile
{
	namespace fs = std::filesystem;
	//bool fileExists(const fs::path& filePath); 
	std::pair<int, bool> fileExists(const fs::path& filePath) noexcept;
	//creates the specified folder
	int createFolder(const fs::path& path);
	//creates specified folder if not existing. Returns true if folder was created
	std::pair<int, bool> createFolderIfMissing(const fs::path& path);
	//std::pair<tderr::tderror, std::uintmax_t> fileSize(const fs::path& path); 
	std::pair<int, std::uintmax_t> getFileSize(const fs::path& path) noexcept; 
	//std::pair<tderr::tderror, std::vector<fs::path>> listFolderContents(const fs::path folderPath, int option);
	//returns the contents of the specified folder:
	//option 0 - all files;
	//option 1 - files only;
	//option 2 - folders only
	std::pair<int, std::vector<fs::path>> listFolderContents(const fs::path& folderPath, int option) noexcept;

	//returns the contents recursively of the specified folder:
	//option 0 - all files;
	//option 1 - files only;
	//option 2 - folders only
	//std::pair<tderr::tderror, std::vector<fs::path>> listFolderContentsRecursive(const fs::path& folderPath, int option) noexcept;
	std::pair<int, std::vector<fs::path>> listFolderContentsRecursive(const fs::path& folderPath, int option) noexcept;
}
