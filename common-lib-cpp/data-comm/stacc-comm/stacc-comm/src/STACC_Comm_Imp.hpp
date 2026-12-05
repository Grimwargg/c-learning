#pragma once

#include "visa_factory.hpp"

class StaccCommImp
{
	private:

		std::unique_ptr<TDVISA::VISA> m_visaHandle{ nullptr };
		//TDVISA::IVI_VISA_Creator m_visaHandle{};
		//std::unique_ptr<TDVISA::VISA> m_visaRef{ m_visaCreator.createVISA() };

		std::vector<unsigned char> m_tx{};
		std::vector<unsigned char> m_rx{};
	
	public:
		
		//constructor
		StaccCommImp(TDVISA::VISAType interfaceType);

		//opens the connection to STACC by specifying the interface name in the form "ASRLx::INSTR" where x is the interface number
		//e.g. for selecting COM4, use "ASRL4::INSTR"
		int open(std::string& resourceName, unsigned int baudrate = 1'000'000);

		//writes the number of commmand bytes specified in 'wrByteCount' from 'data' vector to the STACC device at the specified 'address'
		//returns the response in 'respData' vector
		int write(unsigned char address, const std::vector<unsigned char>& data, std::vector<unsigned char>& respData, int& respByteCount, int wrByteCount = -1);

		//closes the communication from STACC device
		int close();

};