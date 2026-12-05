#include <fstream>
#include "TD_IniWriter.hpp"
#include "file/TD_File.h"
#include "string/TD_String.h"
#include <format>

int tdini::TD_IniWriter::parseFile(const fs::path& filePath)
{
	if (!tdfile::fileExists(filePath).second) return e_fileDoesNotExist;
	std::ifstream file(filePath);
	if (file.fail())
	{	//attempt to recover by clearing the flags
		file.clear();
		file.clear(std::ios_base::eofbit);
		//check again and return if error flag still present
		if (file.fail()) return e_genericFileReadErr;
	}

	std::string line{};

	std::string currentSection{};
	while (std::getline(file, line))
	{
		tdstr::trimWhitespace(line);
		if (isSectionLine(line))
		{	//section line
			currentSection = getSectionFromSectionLine(line);
		}
		else
		{	//line is not a section line
			//std::vector<std::pair<std::string, std::vector<std::pair<std::string, std::string>>>> m_keyList;
			
			if (isKeyLine(line))
			{	//key value line
				auto [keyName, keyVal] = getKeyFromKeyLine(line);

				bool sectionFound{};

				for (int i{}; i < m_keyList.size(); ++i)
				{	//iterate over the list
					//check if current section in list(m_keyList[i].first) is the last section we read
					if (m_keyList[i].first == currentSection)
					{
						m_keyList[i].second.emplace_back(std::make_pair(keyName, keyVal));
						sectionFound = true;
						break;
					}
				}
				if (!sectionFound)
				{	//section was not found in list => add the section with an empty vector
					m_keyList.push_back(std::make_pair(currentSection, std::vector<std::pair<std::string, std::string>>{{keyName, keyVal}}));
				}
			}
		}
	}
}

int tdini::TD_IniWriter::getSectionIndex(const std::string& sectionName)
{
	//std::vector<std::pair<std::string, std::vector<std::pair<std::string, std::string>>>> m_keyList;
	bool found{};
	int foundIndex{-1};
	for (int i{}; i < m_keyList.size(); ++i) 
	{
		if (m_keyList[i].first == sectionName)
		{
			found = true;
			foundIndex = i;
			break;
		}
	}
	return foundIndex;
}

tdini::TD_IniWriter::TD_IniWriter(fs::path filePath) : m_filePath{ filePath }
{
	parseFile(m_filePath);
}

tdini::TD_IniWriter::~TD_IniWriter()
{
	if (m_dataModified) writeToFile();
}

void tdini::TD_IniWriter::writeRawKey(const std::string& sectionName, const std::string& keyName, const std::string& value)
{
	//std::vector<std::pair<std::string, std::vector<std::pair<std::string, std::string>>>> m_keyList;
	int foundIndex = getSectionIndex(sectionName);
	if (foundIndex >= 0)
	{	//section exists
		bool keyFound{};
		for (int i{}; i < m_keyList[foundIndex].second.size(); ++i)
		{	//iterate over all keys in specified section
			if (m_keyList[foundIndex].second[i].first == keyName)
			{	//key found
				m_keyList[foundIndex].second[i].second = value;
				keyFound = true;
				break;
			}
		}
		if (!keyFound)
		{	//key not found, we have to add it
			m_keyList[foundIndex].second.push_back(std::make_pair(keyName, value));
		}
	}
	else
	{	//section does not exist
		m_keyList.push_back(std::make_pair(sectionName, std::vector<std::pair<std::string, std::string>>{{keyName, value}}));
	}
	m_dataModified = true;
}

int tdini::TD_IniWriter::writeString(const std::string& sectionName, const std::string& keyName, const std::string& keyValue)
{
	writeRawKey(sectionName, keyName, '\"' + keyValue + '\"');
	return e_noErr;
}

int tdini::TD_IniWriter::writeBool(const std::string& sectionName, const std::string& keyName, bool keyValue)
{
	writeRawKey(sectionName, keyName, (keyValue) ? "true" : "false");
	return e_noErr;
}

int tdini::TD_IniWriter::writeDouble(const std::string& sectionName, const std::string& keyName, double keyValue)
{
	//this->writeRawKey(sectionName, keyName, std::to_string(keyValue));
	//use std::format to remove the trailing zeroes
	writeRawKey(sectionName, keyName, std::format("{}", keyValue));
	return e_noErr;
}

int tdini::TD_IniWriter::writeInt(const std::string& sectionName, const std::string& keyName, int keyValue)
{
	writeRawKey(sectionName, keyName, std::to_string(keyValue));
	return e_noErr;
}

int tdini::TD_IniWriter::writeToFile()
{
	std::ofstream file(m_filePath);
	//if (file.fail()) return -1;
	if (file.fail())
	{	//attempt to recover by clearing the flags
		file.clear();
		file.clear(std::ios_base::eofbit);
		//check again and return if error flag still present
		if (file.fail()) return e_genericFileReadErr;
	}

	for (const auto& section : m_keyList)
	{	//write section
		file << '[' + section.first + "]\n";
		//write all keys
		for (const auto& key : section.second)
		{
			file << key.first + " = " + key.second + '\n';
		}
		file << '\n';
	}
	return e_noErr;
}
