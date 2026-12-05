#pragma once

#include "TD_IniFile.hpp"
#include <string>
#include <filesystem>
#include <utility>
#include <vector>

namespace fs = std::filesystem;
namespace tdini
{
	class TD_IniWriter : public TD_IniFile
	{
		
		std::vector<std::pair<std::string, std::vector<std::pair<std::string, std::string>>>> m_keyList{};
		fs::path m_filePath{};
		bool m_dataModified{};
		//std::ofstream m_file{};

		int parseFile(const fs::path& filePath);
		//returns section index or -1 if not found
		int getSectionIndex(const std::string& sectionName);

		

	public:
		//constructs the writer and loads a file
		TD_IniWriter(fs::path filePath);
		//constructs the writer
		~TD_IniWriter();
		
		//writes a raw key
		void writeRawKey(const std::string& sectionName, const std::string& keyName, const std::string& value);
		//writes a string value
		int writeString(const std::string& sectionName, const std::string& keyName, const std::string& keyValue);
		//writes a boolean value
		int writeBool(const std::string& sectionName, const std::string& keyName, bool keyValue);
		//writes a double value
		int writeDouble(const std::string& sectionName, const std::string& keyName, double keyValue);
		//writes an integer value
		int writeInt(const std::string& sectionName, const std::string& keyName, int keyValue);
		//writes the stored ini values into the file
		int writeToFile();
	};
}

