#include "TD_Unzipper.h"
#include <cstring>
#include <fstream> 
#include "../zlib/unzip.h"
#include "../file/TD_File.h"



int TD_Unzipper::locateFile(std::string name) //private
{
	int err{ unzLocateFile(m_zlibFile, name.c_str(), 0) };
		
	return err;
}

std::tuple<int, std::string, TD_zlibFileInfo> TD_Unzipper::getCurrentFileInfo() //private
{
	int err{};
	unz_file_info zlibFileInfo{};
	TD_zlibFileInfo fileInfo{};
	u32 extraFieldLength{};
	u32 commentLength{};
	char fileName[255]{};
	err = unzGetCurrentFileInfo(m_zlibFile, &zlibFileInfo, fileName, 0, nullptr, extraFieldLength, nullptr, commentLength);
	if ((err != 0) && (err != -100)) return std::make_tuple(err, "", fileInfo);
	err = unzGetCurrentFileInfo(m_zlibFile, &zlibFileInfo, fileName, zlibFileInfo.size_filename, nullptr, extraFieldLength, nullptr, commentLength);
	std::string strFileName{}; 
	strFileName.assign(fileName, zlibFileInfo.size_filename);
	

	fileInfo.compressed_size = zlibFileInfo.compressed_size;
	fileInfo.compression_method = zlibFileInfo.compression_method;
	fileInfo.crc = zlibFileInfo.crc;
	fileInfo.disk_num_start = zlibFileInfo.disk_num_start;
	fileInfo.dosDate = zlibFileInfo.dosDate;
	fileInfo.external_fa = zlibFileInfo.external_fa;
	fileInfo.flag = zlibFileInfo.flag;
	fileInfo.internal_fa = zlibFileInfo.internal_fa;
	fileInfo.size_filename = zlibFileInfo.size_filename;
	fileInfo.size_file_comment = zlibFileInfo.size_file_comment;
	fileInfo.size_file_extra = zlibFileInfo.size_file_extra;
	fileInfo.uncompressed_size = zlibFileInfo.uncompressed_size;
	fileInfo.version = zlibFileInfo.version;
	fileInfo.version_needed = zlibFileInfo.version_needed;

	fileInfo.tmu_date.tm_hour = zlibFileInfo.tmu_date.tm_hour;
	fileInfo.tmu_date.tm_mday = zlibFileInfo.tmu_date.tm_mday;
	fileInfo.tmu_date.tm_min = zlibFileInfo.tmu_date.tm_min;
	fileInfo.tmu_date.tm_mon = zlibFileInfo.tmu_date.tm_mon;
	fileInfo.tmu_date.tm_sec = zlibFileInfo.tmu_date.tm_sec;
	fileInfo.tmu_date.tm_year = zlibFileInfo.tmu_date.tm_year;

	return make_tuple(err, strFileName, fileInfo);
	
}

std::pair<int, std::string> TD_Unzipper::getCurrentFileName() //private
{
	int err{};
	auto [error, fileName, info] = getCurrentFileInfo();
	if (err != 0) return std::make_pair(err, "");
	else if (error != 0) return std::make_pair(err, "");
	return std::make_pair(err, fileName);
}

int TD_Unzipper::openCurrentFile(const std::string& password) //private
{
	int err{};
	if (password.empty()) err = unzOpenCurrentFile(m_zlibFile);
	else err = unzOpenCurrentFilePassword(m_zlibFile, password.c_str());
	return err;
	
}

int TD_Unzipper::writeCompressedFileToDisk(const fs::path& path, bool overwrite) //private
{
	int error{};
	std::ios::openmode openmode
	{ (overwrite) ? (std::ios::trunc | std::ios::binary) : (std::ios::out | std::ios::binary) };
	auto [fileExistsErr, fileExistsRes] = tdfile::fileExists(path.parent_path());
	if (!fileExistsRes)
	{
		error = tdfile::createFolder(path.parent_path());
		if (error) return error;
	}
	std::ofstream file{ path, openmode};
	auto [err, name, fileInfo] = getCurrentFileInfo();
	constexpr u32 bufferSize{ 1'000'000 };
	char* buffer = new char[bufferSize];
	u32 quotient{ fileInfo.uncompressed_size / bufferSize };
	u32 remainder{ fileInfo.uncompressed_size % bufferSize };
	if (quotient > 0)
	{
		for (u32 i{}; i < quotient; ++i)
		{
			unzReadCurrentFile(m_zlibFile, buffer, bufferSize);
			file.write(buffer, bufferSize);
		}	
	}
	if (remainder > 0)
	{
		unzReadCurrentFile(m_zlibFile, buffer, remainder);
		file.write(buffer, remainder);		
	}
	unzReadCurrentFile(m_zlibFile, buffer, 0);
	delete[] buffer;
	file.close();
	return 0;
}

int TD_Unzipper::closeCurrentFile() //private
{
	int err = unzCloseCurrentFile(m_zlibFile);
	return err;
}

//constructor
TD_Unzipper::TD_Unzipper(const fs::path& filePath) :
	m_zipFilePath{ filePath }, m_strFilePath{ filePath.string() }, m_zlibFile{ 0 }, m_fileOpened{ false }
{
}

//destructor
TD_Unzipper::~TD_Unzipper() 
{
	if (m_fileOpened) unzClose(m_zlibFile); 
}

int TD_Unzipper::openFile()
{
	bool fileOK{};
	m_zlibFile = unzOpen(m_strFilePath.c_str()); 
	fileOK = (m_zlibFile != nullptr);
	if (fileOK) m_fileOpened = true;
	return (fileOK) ? 0 : 1;
}

std::pair<int, u32> TD_Unzipper::getNumberOfFiles()
{
	unz_global_info globalInfo{};
	int err{ unzGetGlobalInfo(m_zlibFile, &globalInfo) };
	return std::make_pair(err, globalInfo.number_entry); 
}

std::pair<int, std::vector<std::string>> TD_Unzipper::enumerateFileNames()
{
	std::vector<std::string> fileNames{};
	int err{};
	auto [error, noOfEntries] = getNumberOfFiles(); 
	if ((error != 0) && (error != -100)) return std::make_pair(error, fileNames);
	for (u32 x{}; x < noOfEntries; ++x)
	{
		if (x == 0) err = unzGoToFirstFile(m_zlibFile); 
		else err = unzGoToNextFile(m_zlibFile); 
		if ((err != 0) && (err != -100)) return std::make_pair(err, fileNames);
		auto [error2, name] = getCurrentFileName();
		if ((error2 != 0) && (error2 != -100)) return std::make_pair(error, fileNames);
		fileNames.emplace_back(name);
	}
	return std::make_pair(err, fileNames);
}

std::pair<int, std::vector<std::pair<std::string, TD_zlibFileInfo>>> TD_Unzipper::enumerateFileContents()
{
	std::vector<std::pair<std::string, TD_zlibFileInfo>> fileContents{};
	int err{};
	auto [error, noOfEntries] = getNumberOfFiles();
	if ((error != 0) && (error != -100)) return std::make_pair(error, fileContents); 
	for (u32 x{}; x < noOfEntries; ++x) 
	{
		if (x == 0) err = unzGoToFirstFile(m_zlibFile);
		else err = unzGoToNextFile(m_zlibFile);
		if ((err != 0) && (err != -100)) return std::make_pair(err, fileContents);
		auto [error2, fileName, fileInfo] = getCurrentFileInfo();	
		if ((error2 != 0) && (error2 != -100)) return std::make_pair(error2, fileContents);
		fileContents.emplace_back(fileName, fileInfo);
	}
	return std::make_pair(err, fileContents); 
}


int TD_Unzipper::extract(const fs::path& targetPath, const std::string& internalName, const std::string& password, bool overwrite)
{
	int err{ locateFile(internalName) };
	if (err != 0) return err;
	
	err = openCurrentFile(password);
	if (err != 0) return err;
	err = writeCompressedFileToDisk(targetPath, overwrite);
	if (err != 0)
	{
		closeCurrentFile(); 
		return err;
	}
	err = closeCurrentFile();
	return err;
}

int TD_Unzipper::extract(const fs::path& targetPath, const std::string& internalName, bool overwrite)
{
	const std::string password{};
	return this->extract(targetPath, internalName, password, overwrite);
}

std::pair<int, std::vector<fs::path>> extractZipFile(const fs::path& zipFilePath, const fs::path& targetDirectory, bool returnExtractedPaths)
{
	int err{};
	//fs::path destPath{ targetDirectory };
	std::vector<fs::path> extractedFiles{};
	TD_Unzipper zipFile(zipFilePath);
	err = zipFile.openFile();
	if (err) return std::make_pair(err, extractedFiles);
	auto [err2, contents] = zipFile.enumerateFileContents();
	if (err2) return std::make_pair(err2, extractedFiles);
	for (const auto& content : contents) 
	{	//take each file in zip
		fs::path tempPath{ content.first }; //initialize a temp path
		fs::path destPath{ targetDirectory }; 
		if (content.second.uncompressed_size) //if internal file is not a folder
		{
			//take each element in path
			for (const auto& element : tempPath)
			{
				//concatenate element to the destination path
				destPath /= element;
			}
			//extract the internal file in the built destination path
			err = zipFile.extract(destPath, content.first, "");
			if (returnExtractedPaths) extractedFiles.emplace_back(destPath);
			if (err) return std::make_pair(err, extractedFiles);
		}
		
	}
	return make_pair(err, extractedFiles);
}
