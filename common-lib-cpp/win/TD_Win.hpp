#pragma once
#include <Windows.h>
#include <vector>
#include <string>

namespace tdwin
{
	enum class SysDirType
	{
		UserHome,
		UserDesktop,
		UserDocuments,
		UserAppData,
		UserTemporary,
		PublicDocuments,
		PublicAppData,
		SystemCoreLibraries,
		ApplicationFiles,
		RootVolumeRoot,
	};

	//returns the contents of the specified folder:
	//option 0 - all files;
	//option 1 - files only;
	//option 2 - folders only
	std::vector<std::string> listFilesInFolder(const std::string& folderPath, int option, const std::string pattern = "*");
	std::pair<int, std::string> getSystemPath(SysDirType type);
}