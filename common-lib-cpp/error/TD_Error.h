#pragma once
#include <utility>
#include <string>


namespace tderr
{
	using tderror = std::pair<int, std::string>;
	

	tderror SetError(int errorCode, std::string& errDescr);
	tderror SetError(int errorCode, std::string& errDescr, tderror& error); 
	tderror MergeErrors(tderror& error1, tderror& error2);  
	tderror MergeErrors(tderror& error1, tderror& error2, tderror& error3);
}