#pragma once
#include <string>
#include <utility>
#include <vector>

namespace tdini
{
	class TD_IniFile
	{
	protected:
		//returns true if line contains a section name
		bool isSectionLine(const std::string& line);
		//returns true if line contains a key value pair
		bool isKeyLine(const std::string& line);
		//returns the section name from the line which contains a section
		std::string getSectionFromSectionLine(const std::string& line);
		//returns the key name and the key value from a key value pair line
		std::pair<std::string, std::string> getKeyFromKeyLine(const std::string& line);
	};

	//=============================ERROR CODES==================================

	const int e_noErr{ 0 };
	const int e_genericErr{ -1000 };
	const int e_genericFileReadErr{ 1 };
	const int e_fileDoesNotExist{ -1 };
	const int e_sectionNotFound{ -2 };
	const int e_keyNotFound{ -3 };
	const int e_unexpectedKeyValue{ -4 };

	//==========================================================================
}

