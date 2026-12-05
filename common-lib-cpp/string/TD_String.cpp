#include <algorithm>
#include <random>
#include <sstream>
#include <iomanip>
#include "TD_String.h"

namespace tdstr
{
	// reverses a string
	void reverseString(std::string& string)
	{
		std::reverse(string.begin(), string.end());
	}

	std::string generateRandomName(int noOfchars, bool includeNumbers)
	{
		//const std::string characters{ "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789" };
		const char* characters{ "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789" };
		constexpr size_t charactersSize = 62;

		std::string result(noOfchars, 'a');

		std::random_device rd;
		std::mt19937 gen(rd());
		int maxRandNo = includeNumbers ? charactersSize - 1 : charactersSize - 11;
		std::uniform_int_distribution<int> dis(0, maxRandNo);

		for (int i{}; i < noOfchars; ++i)
		{
			result[i] = characters[dis(gen)];
		}
		return result;
	}

	//splits a string at the specified offset and returns two strings
	std::pair<std::string, std::string> splitString(const std::string& string, int offset)  
	{
		return std::make_pair(string.substr(0, offset), string.substr(offset));
	}

	std::string generateGUID()
	{
		// Create a random device object to seed the random number generator
		std::random_device rd;

		// Create a random number generator seeded with the random device
		std::mt19937 gen(rd());

		// Create a uniform distribution object to generate random 32-bit integers
		std::uniform_int_distribution<uint32_t> dis;

		// Generate four random 32-bit integers
		uint32_t data[4]{};

		for (auto& d : data)
		{
			d = dis(gen);
		}

		// Create a stringstream object to format the GUID
		std::stringstream ss{};

		ss << std::hex << std::setfill('0');

		// Format the string according to the GUID version 4 specs
		ss << std::setw(8) << data[0] << '-';
		ss << std::setw(4) << (data[1] >> 16) << '-';
		ss << std::setw(4) << ((data[1] & 0xFFFF) | 0x4000) << '-';
		ss << std::setw(4) << ((data[2] >> 16) & 0x0FFF | 0x8000) << '-';
		ss << std::setw(4) << (data[2] & 0xFFFF) << std::setw(8) << data[3];

		// Convert the formatted GUID to a string
		std::string guid = ss.str();

		// Convert the GUID string to uppercase
		std::transform(guid.begin(), guid.end(), guid.begin(), ::toupper);

		return guid;
	}
}