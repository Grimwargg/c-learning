#include "TD_Numeric.h"
#include <utility>

namespace tdnum
{
	
	u64 JoinNumbers(u32 hi, u32 low)
	{
		//return ((hi << 32) | low);
		return ((static_cast<u64>(hi)) << 32) | (static_cast<u64>(low));
	}
	
	u32 JoinNumbers(u16 hi, u16 low)
	{
		return ((static_cast<u32>(hi)) << 16) | (static_cast<u32>(low));
	}
	u32 JoinNumbers(u8 hiHi, u8 hiLow, u8 lowHi, u8 lowLow)
	{
		return ((static_cast<u32>(hiHi)) << 24) | ((static_cast<u32>(hiLow)) << 16) | ((static_cast<u32>(lowHi)) << 8) | static_cast<u32>(lowLow);
	}

	u16 JoinNumbers(u8 hi, u8 low)
	{
		return ((static_cast<u16>(hi)) << 8) | low;
	}

	std::pair<u32, u32> SplitNumber(u64 x)
	{
		u64 temp1 = x & 0x00000000FFFFFFFF;
		u64 temp2 = x & 0xFFFFFFFF00000000;
		return std::make_pair(static_cast<u32>(temp2 >> 32), static_cast<u32>(temp1));
	}

	std::pair<u16, u16> SplitNumber(u32 x)
	{
		u32 temp1 = x & 0x0000FFFF;
		u32 temp2 = x & 0xFFFF0000;
		return std::make_pair(static_cast<u16>(temp2 >> 16), static_cast<u16>(temp1));
	}

	std::pair<u8, u8> SplitNumber(u16 x)
	{
		u16 temp1 = x & 0x00FF;
		u16 temp2 = x & 0xFF00;
		return std::make_pair(static_cast<u8>(temp2 >> 8), static_cast<u8>(temp1));

	}
}