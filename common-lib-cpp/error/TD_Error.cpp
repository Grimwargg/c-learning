#include "TD_Error.h"

namespace tderr
{
	tderror SetError(int errorCode, std::string& errDescr)
	{
		return std::make_pair(errorCode, errDescr); 
	}

	tderror SetError(int errorCode, std::string& errDescr, tderror& error)
	{
		//return error if error is present
		if (error.first != 0) return error;
		return std::make_pair(errorCode, errDescr);
	}

	tderror MergeErrors(tderror& error1, tderror& error2)
	{
		return (error1.first != 0) ? error1 : error2;
	}

	tderror MergeErrors(tderror& error1, tderror& error2, tderror& error3)
	{
		if (error1.first != 0) return error1;
		else return (error2.first != 0) ? error2 : error3; 
	}
}