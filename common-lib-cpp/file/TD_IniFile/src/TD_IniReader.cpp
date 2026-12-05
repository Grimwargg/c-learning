#include "TD_IniReader.hpp"
#include "string\TD_String.h"
#include "file\TD_File.h"
#include <cctype>
#include <algorithm>
//#include <iostream>


namespace tdini
{
	std::pair<int, unsigned long long> TD_IniReader::getSectionPos(const std::string& sectionName)
	{
		if (m_sectionMap.contains(sectionName)) return std::make_pair(e_noErr, m_sectionMap[sectionName]);
		if (fileFail()) return std::make_pair(e_genericFileReadErr, 0);
		
		m_file.seekg(0);
		std::string line{};

		while (std::getline(m_file, line))
		{
			tdstr::trimWhitespace(line);
			if (isSectionLine(line))
			{	//section line
				//check if section name matches
				if (getSectionFromSectionLine(line) == sectionName)
				{	//section name matches
					m_sectionMap[sectionName] = m_file.tellg();
					return std::make_pair(e_noErr, m_file.tellg());
				}
			}
		}
		return std::make_pair(e_sectionNotFound, 0ull);
	}

	bool TD_IniReader::fileFail() noexcept
	{
		if (m_file.fail())
		{	//attempt to recover by clearing the flags
			try
			{
				m_file.clear();
				m_file.clear(std::ios_base::eofbit);
			}
			catch (...)
			{
				//do nothing
			}
			//check again and return if error flag still present
			if (m_file.fail()) return true;
		}
		return false;
	}


	TD_IniReader::TD_IniReader(const fs::path& filePath)
	{
		loadFile(filePath);
	}


	int TD_IniReader::loadFile(const fs::path& filePath)
	{
		if (!tdfile::fileExists(filePath).second) return e_fileDoesNotExist;
		if (m_fileLoaded) m_file.close();

		m_file.open(filePath);
		m_fileLoaded = true;
		m_sectionMap.clear();

		return e_noErr;
	}

	std::pair<int, std::string> TD_IniReader::getKeyValue(const std::string& sectionName, const std::string& keyName)
	{
		std::string line{};
		auto [sectionErr, sectionPos] = getSectionPos(sectionName);
		if (sectionErr) return std::make_pair(sectionErr, "");

		if (fileFail()) return std::make_pair(e_genericFileReadErr, "");
		
		m_file.seekg(sectionPos);
		while (std::getline(m_file, line))
		{
			if (isKeyLine(line)) 
			{	//this is a key line
				//get the key name and the key value from the line
				auto [currentKeyName, currentKeyVal] = getKeyFromKeyLine(line);
				//check if key name matches
				if (currentKeyName == keyName)
				{	//current key is the one we are looking for
					return std::make_pair(e_noErr, currentKeyVal);
				}
			}
		}
		return std::make_pair(e_keyNotFound, "");
	}

	std::pair<int, bool> TD_IniReader::readBool(const std::string& sectionName, const std::string& keyName, bool defaultVal) noexcept
	{
		//get key value as string
		auto [err, keyStr] = getKeyValue(sectionName, keyName);
		//check if error
		if (err) return std::make_pair(err, defaultVal);
		//convert key string to lowercase
		tdstr::toLowerCaseString(keyStr);
		//check if string has valid values ("true", "false", "1" or "0");
		if ((keyStr == "true") || (keyStr == "false") || (keyStr == "1") || (keyStr == "0"))
		{
			bool result{ ((keyStr == "true") || (keyStr == "1")) ? true : false};
			return std::make_pair(e_noErr, result);
		}
		else return std::make_pair(e_unexpectedKeyValue, defaultVal);
	}

	std::pair<int, std::string> TD_IniReader::readString(const std::string& sectionName, const std::string& keyName, const std::string& defaultVal) noexcept
	{
		//get key value as string
		auto [err, keyStr] = getKeyValue(sectionName, keyName);
		//check if error
		if (err) return std::make_pair(err, defaultVal);
		//check if read key string size is valid
		if (keyStr.size() < 2) return std::make_pair(e_unexpectedKeyValue, defaultVal);
		//check if string is enclosed in double quotes
		if ((keyStr.front() == '\"') && (keyStr.back() == '\"'))
		{
			return std::make_pair(e_noErr, keyStr.substr(1, keyStr.size() - 2));
		}
		else return std::make_pair(e_unexpectedKeyValue, defaultVal);//unexpected key value
	}
	std::pair<int, int> TD_IniReader::readInt(const std::string& sectionName, const std::string& keyName, int defaultVal) noexcept
	{ 
		int result{};
		
		//get key value as string
		auto [err, keyStr] = getKeyValue(sectionName, keyName);
		//check if error
		if (err) return std::make_pair(err, defaultVal);
		
		/*
		//check if string has valid values - 1st char can be "-" or "+" or a digit, all the other must be digits
		if (std::all_of(std::next(keyStr.begin()), keyStr.end(), [](unsigned char uch) {return std::isdigit(uch); }))
		{
			if ((std::isdigit(static_cast<unsigned char>(keyStr.front()))) || 
				(keyStr.front() == '-') ||
				(keyStr.front() == '+'))
			return std::make_pair(0, std::stoi(keyStr)); 
		}
		else return std::make_pair(-2, defaultVal);//unexpected key value
		*/

		try
		{
			result = std::stoi(keyStr);
		}
		catch (std::invalid_argument)
		{
			err = e_unexpectedKeyValue;
		}
		catch (std::out_of_range)
		{
			err = e_unexpectedKeyValue;
		}
		catch (...)
		{
			err = e_genericErr;
		}
		return std::make_pair(err, result);
	}

	std::pair<int, double> TD_IniReader::readDouble(const std::string& sectionName, const std::string& keyName, double defaultVal) noexcept
	{
		double result{};
		//get key value as string
		auto [err, keyStr] = getKeyValue(sectionName, keyName);
		//check if error
		if (err) return std::make_pair(err, defaultVal);

		try
		{
			result = std::stod(keyStr);
		}
		catch (std::invalid_argument)
		{
			err = e_unexpectedKeyValue;
		}
		catch (std::out_of_range)
		{
			err = e_unexpectedKeyValue;
		}
		catch (...)
		{
			err = e_genericErr;
		}
		return std::make_pair(err, result);
	}

	std::vector<std::string> TD_IniReader::getSections() noexcept
	{
		std::vector<std::string> sectionList{};
		
		if (fileFail()) return sectionList;
		
		m_file.seekg(0);
		std::string line{};

		while (std::getline(m_file, line))
		{
			tdstr::trimWhitespace(line);
			if (isSectionLine(line))
			{	//section line
				//auto[] = this->getSectionFromSectionLine(line)
				std::string sectionName{getSectionFromSectionLine(line)};

				sectionList.push_back(sectionName);
				if (!m_sectionMap.contains(sectionName)) m_sectionMap[sectionName] = m_file.tellg();
				
			}
		}
		return sectionList;
	}

	std::vector<std::string> TD_IniReader::getKeyNames(const std::string& sectionName) noexcept
	{
		std::vector<std::string> keyNames{};
		auto [sectionErr, sectionPos] = getSectionPos(sectionName);
		if (sectionErr) return keyNames;
		
		if (fileFail()) return keyNames;
		
		//set position of the file to the specified section name position
		m_file.seekg(sectionPos);

		std::string line{};
		while (std::getline(m_file, line))
		{
			tdstr::trimWhitespace(line);

			size_t tokenIndex = line.find('=');
			if (isKeyLine(line))			
			{	//key line
				keyNames.emplace_back(getKeyFromKeyLine(line).first);
			}
		}
	}
	
}
