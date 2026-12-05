#include "TD_IniFile.hpp"
#include "string/TD_String.h"

bool tdini::TD_IniFile::isSectionLine(const std::string& line)
{
	if (line.size() < 3ull) return false;
	return ((line.front() == '[') && (line.back() == ']'));
}

bool tdini::TD_IniFile::isKeyLine(const std::string& line)
{
	return ((line.find('=')) != std::string::npos);
}

std::string tdini::TD_IniFile::getSectionFromSectionLine(const std::string& line)
{
	int startIndex{ -1 };
	int stopIndex{ -1 };
	bool startIndexFound{};
	for (int i{}; i < line.size(); ++i)
	{
		if (startIndexFound)
		{
			if (line[i] == ']')
			{
				stopIndex = i;
				break;
			}
		}
		else
		{	//stop index not found
			if (line[i] == '[')
			{
				startIndexFound = true;
				startIndex = i;
			}
		}
	}
	return line.substr(startIndex + 1, (stopIndex - startIndex) - 1);
}

std::pair<std::string, std::string> tdini::TD_IniFile::getKeyFromKeyLine(const std::string& line)
{
	std::string::size_type tokenIndex = line.find('=');
	if (tokenIndex != std::string::npos)
	{	//key value line
		std::string keyName{ line.substr(0, tokenIndex) };
		tdstr::trimWhitespace(keyName);
		std::string keyVal{ line.substr(tokenIndex + 1, (line.size() - tokenIndex) - 1) };
		tdstr::trimWhitespace(keyVal);

		return std::make_pair(keyName, keyVal);
	}
	return std::pair<std::string, std::string>();
}
