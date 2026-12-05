#pragma once
#include <string>
#include <utility>
#include <algorithm>

namespace tdstr
{
	//transforms the characters of the provided string into uppercase characters
	inline void toUpperCaseString(std::string& string)
	{
		std::transform(string.begin(), string.end(), string.begin(),
			[](unsigned char c) { return std::toupper(c); }); 
	}

	//transforms the characters of the provided string into lowercase characters
	inline void toLowerCaseString(std::string& string)
	{
		std::transform(string.begin(), string.end(), string.begin(),
			[](unsigned char c) { return std::tolower(c); });
	}

	//returns a uppercase string of the provided string
	inline std::string getAsUpperCaseString(const std::string& string)
	{
		std::string upperCaseStr{ string };
		toUpperCaseString(upperCaseStr);
		return std::move(upperCaseStr);
	}

	//returns a lowercase string of the provided string
	inline std::string getAsLowerCaseString(const std::string& string)
	{
		std::string lowCaseStr{ string };
		toLowerCaseString(lowCaseStr);
		return std::move(lowCaseStr);
	}


	void reverseString(std::string& string);

	//generates a random name with the specified number of characters
	std::string generateRandomName(int noOfchars, bool includeNumbers = false);

	// generates a random string which conforms with GUID rules
	std::string generateGUID();

	//splits the specified string in two strings at the specified offset
	std::pair<std::string, std::string> splitString(const std::string& string, int offset);

	//removes whitespaces before, after or both from str
	//mode 0 - both leading and trailing, 1 - leading only, 2 - trailing only
	inline void trimWhitespace(std::string& str, int mode = 0)
	{
		//mode 0 - both leading and trailing, 1 - leading only, 2 - trailing only
		//uses mode = 0 for any other values than 0, 1 or 2
		//https://gcc.gnu.org/onlinedocs/gcc-14.1.0/libstdc++/manual/manual/strings.html#strings.string.simple
		std::string::size_type  notwhite;
		//if ((mode == 1) || (mode == 0))
		if (mode != 2)
		{
			// trim leading whitespace
			notwhite = str.find_first_not_of(" \t\n");
			str.erase(0, notwhite);
		}
		//if ((mode == 2) || (mode == 0))
		if (mode != 1)
		{
			// trim trailing whitespace
			notwhite = str.find_last_not_of(" \t\n");
			str.erase(notwhite + 1);
		}
	}
}