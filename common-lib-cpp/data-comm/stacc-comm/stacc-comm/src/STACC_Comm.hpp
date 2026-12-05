#pragma once
#include <string>
#include <vector>
#include "visa_factory.hpp"

class StaccCommImp;

class STACC_Comm
{
    StaccCommImp* m_pStaccCommImp{ nullptr };

    public:
        
        STACC_Comm(TDVISA::VISAType interfaceType);
        ~STACC_Comm();

		//opens the connection to STACC by specifying the interface name in the form "ASRLx::INSTR" where x is the interface number
		//e.g. for selecting COM4, use "ASRL4::INSTR"
		int open(std::string& resourceName, unsigned int baudrate = 1'000'000);

		//writes the number of commmand bytes specified in 'wrByteCount' from 'data' vector to the STACC device at the specified 'address'
		//returns the response in 'respData' vector
		int write(unsigned char address, const std::vector<unsigned char>& data, std::vector<unsigned char>& respData, int& respByteCount, int wrByteCount = -1);

		//closes the communication from STACC device
		int close();
};
