#pragma once
#include <cstdint> // for uintx_t data types with fixed lengths
#include <utility>
#include <random>

using u8 = uint8_t;
using i8 = int8_t;
using u16 = uint16_t;
using i16 = int16_t;
using u32 = uint32_t;
using i32 = int32_t;
using u64 = uint64_t;
using i64 = int64_t;


namespace tdnum
{
	template <typename T>
	inline bool GetBit(T num, int bitNumber) 
		//returns true if specified bit in number is set
	{
		return (num & (1 << bitNumber)) != 0;
	}

	template <typename T>
	inline T SetBit(T num, int bitNumber)
	{
		return num | (1 << bitNumber);
	}

	template <typename T>
	inline void SetBitInPlace(T& num, int bitNumber)
	{
		num = num | (1 << bitNumber);
	}

	template <typename T>
	inline T ClearBit(T num, int bitNumber)
	{
		T mask = ~(1 << bitNumber);
		return num & mask;
	}
	template <typename T>
	inline void ClearBitInPlace(T& num, int bitNumber)
	{
		T mask = ~(1 << bitNumber);
		num = num & mask;
	}

	//generates a double random number in the specified range
	inline double randomNumber(double lowValue = 0.0, double highValue = 1.0)
	{
		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_real_distribution<double> dis(lowValue, highValue);
		return dis(gen);
	}

	//generates a int random number in the specified range
	inline int randomNumber(int lowValue = 0, int highValue = 1)
	{
		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_int_distribution<int> dis(lowValue, highValue);
		return dis(gen);
	}

	u64 JoinNumbers(u32 hi, u32 low);
	u32 JoinNumbers(u16 hi, u16 low);
	u32 JoinNumbers(u8 hiHi, u8 hiLow, u8 lowHi, u8 lowLow);
	u16 JoinNumbers(u8 hi, u8 low);
	std::pair<u32, u32> SplitNumber(u64 x);
	std::pair<u16, u16> SplitNumber(u32 x);
	std::pair<u8, u8> SplitNumber(u16 x);
}