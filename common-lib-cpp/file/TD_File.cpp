#include "TD_File.h"
#include <filesystem>


namespace tdfile
{
	namespace fs = std::filesystem;
	
	std::pair<int, bool> fileExists(const fs::path& filePath) noexcept
	{
		std::error_code ec;
		bool fileExists =  fs::exists(filePath, ec);
		return std::make_pair(ec.value(), fileExists);
	}

	int createFolder(const fs::path& path)
	{
		std::error_code ec{};
		if (path.has_extension()) return -1;
		
		//bool return value can be ignored since sometimes is false even if folder is created (fs::create_directories)
		//this happens when path ends with slash
		//https://stackoverflow.com/questions/60130796/return-value-of-stdfilesystemcreate-directories-on-paths-with-trailing-sla
		fs::create_directories(path, ec);
		return ec.value();
	}

	std::pair<int, bool> createFolderIfMissing(const fs::path& path)
	{
		std::pair<int, bool> result{};
		
		if (!path.has_extension())
		{	//path is to a directory
			auto [fileExistsErr, fileExistsRes] = fileExists(path);
			result.first = fileExistsErr;
			if (fileExistsErr) return result;
			if (!fileExistsRes)
			{	//file does not exist
				result.first = createFolder(path);
				if (result.first == 0) result.second = true;
			}
		}
		else
		{	//path is not a directory
			return std::make_pair(-1, false);
		}
		return result;
	}

	/*std::pair<tderr::tderror, std::uintmax_t> fileSize(const fs::path& path)
	{
		std::uintmax_t size{};
		int errorCode{}; 
		std::string errorDescr{}; 
		try
		{
			size = fs::file_size(path);
		}
		catch (fs::filesystem_error e)
		{
			auto x{ e.code() };
			errorCode = x.value();
			errorDescr = e.what();
		}
		catch (...)
		{
			errorCode = 65535; 
			errorDescr = "defaul exception caught in tdfile::FileSize()!"; 
		}
		return { {errorCode, errorDescr}, size };

	}*/

	std::pair<int, std::uintmax_t> getFileSize(const fs::path& path) noexcept
	{
		auto [fileExistsErr, fileExistsRes] = fileExists(path);
		if (!fileExistsRes) return { -1, 0ull };
		std::error_code ec;
		uintmax_t size = fs::file_size(path, ec);
		if (ec.value()) return { ec.value(), 0 };
		else return {0, size};
	}

	
	//std::pair<tderr::tderror, std::vector<fs::path>> listFolderContents(const fs::path folderPath, int option)
	//{
	//	//option 0 - all files;
	//	//option 1 - files only;
	//	//option 2 - folders only
	//	std::vector<fs::path> fileList{};
	//	fs::directory_entry file{};
	//	fs::directory_iterator start{ folderPath };
	//	fs::directory_iterator end{};
	//	std::error_code ec{};
	//	tderr::tderror err{};

	//	for (auto iter{ start }; iter != end; ++iter)
	//	{
	//		switch (option)
	//		{
	//		case 0: fileList.emplace_back(iter->path()); 
	//			break;
	//		case 1:
	//			if (!fs::is_directory(iter->path(), ec)) fileList.emplace_back(iter->path()); 
	//			break;
	//		case 2: if (fs::is_directory(iter->path(), ec)) fileList.emplace_back(iter->path()); 
	//			break;
	//		}
	//	}
	//	if (ec) 
	//	{
	//		err.first = ec.value();
	//		err.second = ec.message();
	//	}
	//	return { err, fileList };
	//	
	//}

	std::pair<int, std::vector<fs::path>> listFolderContents(const fs::path& folderPath, int option) noexcept
	{
		std::vector<fs::path> fileList{};
		//fs::directory_entry file{}; 
		try
		{
			fs::directory_iterator start{ folderPath };
		}
		catch (fs::filesystem_error err)
		{
			/*std::cout << "exception caught when initializing dir iterator: " << err.what() << '\n';
			std::cout << "exception error code: " << err.code().value() << '\n';*/
			return { err.code().value(), fileList };
		}
		fs::directory_iterator end{}; 
		std::error_code ec{}; 
		fs::directory_iterator start{ folderPath };
				
		for (auto iter{ start }; iter != end; ++iter)
			{
			
			fs::path path{};
			bool isDir{};
			int ecVal{};
				switch (option)
				{
				case 0: 
					fileList.emplace_back(iter->path()); 
					break;
				case 1:				
					if (!fs::is_directory(iter->path(), ec)) fileList.emplace_back(iter->path()); 
					break;
				case 2: 
					if (fs::is_directory(iter->path(), ec)) fileList.emplace_back(iter->path()); 
					break;
				}
			}
		return { ec.value(), fileList };

	}

	std::pair<int, std::vector<fs::path>> listFolderContentsRecursive(const fs::path& folderPath, int option) noexcept
	{
		std::vector<fs::path> fileList{};
		fs::recursive_directory_iterator start{ folderPath };
		fs::recursive_directory_iterator end{};
		std::error_code ec{};
		tderr::tderror err{};

		for (auto iter{ start }; iter != end; ++iter)
		{
			switch (option)
			{
			case 0: fileList.emplace_back(iter->path());
				break;
			case 1:
				if (!fs::is_directory(iter->path(), ec)) fileList.emplace_back(iter->path());
				break;
			case 2: 
				if (fs::is_directory(iter->path(), ec)) fileList.emplace_back(iter->path());
				break;
			}
		}
		return { ec.value(), fileList };
	}

	/*std::pair<tderr::tderror, std::vector<fs::path>> listFolderContentsRecursive(const fs::path& folderPath, int option)
	{
		std::vector<fs::path> fileList{};  
		fs::recursive_directory_iterator start{ folderPath }; 
		fs::recursive_directory_iterator end{}; 
		std::error_code ec{};
		tderr::tderror err{};
		
		for (auto iter{ start }; iter != end; ++iter)
		{
			switch (option)
			{
			case 0: fileList.emplace_back(iter->path()); 
				break;
			case 1:
				if (!fs::is_directory(iter->path(), ec)) fileList.emplace_back(iter->path()); 
				break;
			case 2: if (fs::is_directory(iter->path(), ec)) fileList.emplace_back(iter->path()); 
				break;
			}
		}
		if (ec)
		{
			err.first = ec.value();  
			err.second = ec.message(); 
		}
		return { err, fileList };
	}*/
	
}