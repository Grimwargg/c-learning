#pragma once
#include "TD_IniFile.hpp"
#include <fstream>
#include <filesystem>

#include <string>
#include <unordered_map>


namespace fs = std::filesystem;
namespace tdini
{
	
	class TD_IniReader : public TD_IniFile
	{
		std::ifstream m_file{};
		//stores a map with section name and file position
		std::unordered_map<std::string, unsigned long long> m_sectionMap{};
		bool m_fileLoaded{};

		std::pair<int, unsigned long long> getSectionPos(const std::string& sectionName);
		bool fileFail() noexcept;
	

	public:
		//constructs the reader and loads a file
		TD_IniReader(const fs::path& filePath);
		//constructs the reader
		TD_IniReader() {};

		int loadFile(const fs::path& filePath);
		
		std::pair<int, std::string> getKeyValue(const std::string& sectionName, const std::string& keyName);
		
		std::pair<int, bool> readBool(const std::string& sectionName, const std::string& keyName, bool defaultVal = false) noexcept;
		
		std::pair<int, std::string> readString(const std::string& sectionName, const std::string& keyName, const std::string& defaultVal = "") noexcept;
		
		std::pair<int, int> readInt(const std::string& sectionName, const std::string& keyName, int defaultVal = 0) noexcept;

		std::pair<int, double> readDouble(const std::string& sectionName, const std::string& keyName, double defaultVal = 0.0) noexcept;

		std::vector<std::string> getSections() noexcept;

		std::vector<std::string> getKeyNames(const std::string& sectionName) noexcept;
	};
}

