#pragma once
#include <vector>

namespace TDCAN
{
	struct FrameData
	{
		unsigned int id{};
		bool extId{};
		unsigned int dlc{};
		std::vector<unsigned char> data{};
	};

	class CAN
	{
	private:
		//int m_protocol{};
		//uint32_t m_baud{ 500'000 };
		//uint32_t m_fd_baud{ 2'000'000 };
	public:

		int m_protocol{}; 
		unsigned int m_baud{ 500'000 }; 
		unsigned int m_fd_baud{ 2'000'000 }; 
		
		//configures the CAN:
		//protocol: 
		//0 - CAN 2.0
		//1 - CAN FD
		//2 - CAN FD with BRS
		//baud - baudrate in case of protocol 0 and ID baudrate in case of protocol 1 or 2;
		//fd_baud - FD baudrate in case of protocol 1 or 2.
		void config(int protocol = 0, unsigned int baud = 500'000, unsigned int fd_baud = 2'000'000)
		{
			m_protocol = protocol;
			m_baud = baud;
			m_fd_baud = fd_baud;
		};

		//opens the CAN interface:
		//hwIndex - hardware index
		//chIndex - channel index
		virtual int openInterface(int hwIndex = 0, int chIndex = 0);

		//transmits the provided frame
		virtual int transmitFrame(FrameData& frameData);

		//reads a frame and copies the data in provided frame, frameValid will be false if rx queue is empty
		virtual int readFrame(FrameData& FrameData, bool& frameValid);

		//closes the CAN interface
		virtual int closeInterface();
	};
}


