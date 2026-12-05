#pragma once

#include <vector>
#include <string>	

namespace TDVISA
{
	// VISAType enum to select the type of the VISA object
	enum class VISAType { IVI_VISA, FTDI_VISA };
	
	struct deviceData
	{
	    std::string m_name{};
	    std::string m_descr{};
	};

	// Abstract base class
	class VISA
	{
		public:

			virtual ~VISA() = default;

			// Public interface methods

			virtual int open(const std::string& name) = 0;
			virtual int close() = 0;
			
			virtual int configSerial(unsigned int baudrate, unsigned short dataBits, unsigned short flowControl,
							         unsigned short parity, unsigned short stopBits, unsigned int timeout, bool enableReadTermChar, unsigned char termChar) = 0;

			virtual int configSerialBaud(unsigned int baudrate) = 0;
			virtual int configSerialDataBits(unsigned short dataBits) = 0;

			// flow control 0 - none, 1 - XON_XOFF, 2 - RTS_CTS, 4 - DTR_DSR
			virtual int configSerialFlowCtrl(unsigned short flowControl) = 0;

			//parity 0 - none, 1 - odd, 2 - even, 3 - mark, 4 - space
			virtual int configSerialParity(unsigned short parity) = 0;

			virtual int configSerialTimeout(unsigned int timeout) = 0;
			virtual int configSerialTerminateRead(bool enableTermChar, unsigned char termChar) = 0;
			
			//stop bits one - 10, one5 - 15, two - 20
			virtual int configSerialStopBits(unsigned short stopBits) = 0;
			
			virtual int configSerialReplaceChar(unsigned char replaceChar);

			virtual int getSerialInterfaces(std::vector<deviceData>& interfaces) const = 0;
			virtual int getSerialBytesAtPort(unsigned int& bytesAtPort) = 0;
			
			
			virtual int write(std::vector<unsigned char>& data, int count = -1, bool async = false) = 0;			
			virtual int read(std::vector<unsigned char>& data, int noOfBytesToRead, bool async = false) = 0;
	};
}
