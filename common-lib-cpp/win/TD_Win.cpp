#include "TD_Win.hpp"
#include "shlobj_core.h"

namespace tdwin
{
	std::vector<std::string> listFilesInFolder(const std::string& folderPath, int option, const std::string pattern)
	{
		std::string temp{};
		if (!(folderPath.ends_with("\\")) || (!(folderPath.ends_with("/")))) temp = "/";
		std::vector<std::string> names{};
		std::string searchPath = folderPath + temp + pattern;
		WIN32_FIND_DATAA fd;
		HANDLE hFind = ::FindFirstFileA(searchPath.c_str(), &fd);
		if (hFind != INVALID_HANDLE_VALUE)
		{
			do
			{
				switch (option)
				{
				case 0:	//all files
						names.push_back(fd.cFileName);
					break;
				case 1:	//files only
					if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
						names.push_back(fd.cFileName);
					break;
				case 2:	//folders only
					if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
						names.push_back(fd.cFileName); 
					break;
				}
			} while (::FindNextFileA(hFind, &fd));
			::FindClose(hFind);
		}
		return names;
	}

	std::pair<int, std::string> getSystemPath(SysDirType type)
	{
        bool userTemp{};
        KNOWNFOLDERID folderId;
        switch (type)
        {
        case SysDirType::UserHome:
            folderId = FOLDERID_Profile;
            break;
        case SysDirType::UserDesktop:
            folderId = FOLDERID_Desktop;
            break;
        case SysDirType::UserDocuments:
            folderId = FOLDERID_Documents;
            break;
        case SysDirType::UserAppData:
            folderId = FOLDERID_LocalAppData;
            break;
        case SysDirType::UserTemporary:
            folderId = FOLDERID_LocalAppData;
            userTemp = true;
            //disabled because it returns the path w/ incorrect username
            //{
            //    /*char tempPath[MAX_PATH];
            //    DWORD length = GetTempPath2A(MAX_PATH, tempPath);
            //    if (length == 0 || length > MAX_PATH)
            //    {
            //        return std::make_pair(-4, "local app data folder could not be read");
            //    }
            //    return std::make_pair(0, std::string(tempPath));*/
            //    //=========================================================================================
            //    // wchar version -> returns same shit
            //    wchar_t tempPath[MAX_PATH];
            //    DWORD pathLength = GetTempPathW(MAX_PATH, tempPath);
            //    if ((pathLength == 0) || (pathLength > MAX_PATH))
            //    {
            //        return std::make_pair(-4, "local app data folder could not be read");
            //    }
            //    std::wstring tempPathW(tempPath);
            //    if (tempPathW.empty()) return std::make_pair(-4, "wstr returned is empty");
            //    int requiredSize = WideCharToMultiByte(CP_UTF8, 0, tempPathW.c_str(), -1, nullptr, 0, nullptr, nullptr);
            //    if (requiredSize <= 0) return std::make_pair(-4, "wstr conversion failed");
            //    std::string result(requiredSize - 1, '\0');
            //    WideCharToMultiByte(CP_UTF8, 0, tempPathW.c_str(), -1, &result[0], requiredSize, nullptr, nullptr);
            //    return std::make_pair(0, result);
            //}
            break; 
        case SysDirType::PublicDocuments:
            folderId = FOLDERID_PublicDocuments;
            break;
        case SysDirType::PublicAppData:
            folderId = FOLDERID_ProgramData;
            break;
        case SysDirType::SystemCoreLibraries:
            folderId = FOLDERID_System;
            break;
        case SysDirType::ApplicationFiles:
            folderId = FOLDERID_ProgramFiles;
            break;
        case SysDirType::RootVolumeRoot:
        {
            folderId = FOLDERID_ComputerFolder;
            char windowsPath[MAX_PATH];
            UINT winDirLength = GetWindowsDirectoryA(windowsPath, MAX_PATH);
            if ((winDirLength == 0) || (winDirLength > MAX_PATH))
            {
                return std::make_pair(-5, "root folder could not be read");
            }
            //std::string rootPath(windowsPath, 3);
            return std::make_pair(0, std::string(windowsPath, 3));
        }
        default:
            return std::make_pair(-1, "type not valid");
        }

        PWSTR path = nullptr;
        HRESULT result = SHGetKnownFolderPath(folderId, 0, nullptr, &path);
        if (FAILED(result)) return std::make_pair(-2, "generic error");

        std::wstring wsPath(path);
        if (userTemp) wsPath.append(L"\\Temp");
        //std::string sPath(wsPath.begin(), wsPath.end());

        return std::make_pair(0, std::string(wsPath.begin(), wsPath.end()));
	}

	
}