#include "stacc_comm_imp.hpp"
#include <thread>

StaccCommImp::StaccCommImp(TDVISA::VISAType interfaceType)
{
	// Create VISA interface instance
	// If create throws the invalid_argument exception, constructor exists imediately and no instance of StaccCommImp is created
	m_visaHandle = TDVISA::VISAFactory::create(interfaceType);
	
	//reserve memory for tx and rx vectors
	m_tx.reserve(255);
	m_rx.reserve(255);

	for (size_t i{}; i < 255; ++i)
	{	
		//initialize all elements of tx and rx with 0
		m_tx.push_back(0);
		m_rx.push_back(0);
	}
}

int StaccCommImp::open(std::string& resourceName, unsigned int baudrate)
{

	int status = m_visaHandle->open(resourceName);
	if (status) return status;

	status = m_visaHandle->configSerial(baudrate, 8, 0, 0, 10, 5000, false, 0x0A);
	if (status) return status;

	return m_visaHandle->configSerialReplaceChar(0xFF);
}

int StaccCommImp::write(unsigned char address, const std::vector<unsigned char>& data, std::vector<unsigned char>& respData, int& respByteCount, int wrByteCount)
{
	int status{};
	unsigned char crc{};				//computed crc
	unsigned char length{};				//computed length
	if (data.size() == 0) return -2;	//invalid data vector (0 length)
	if (data.size() > 250) return -3;	//invalid data vector (length too big)

	m_tx[0] = address;
	//write address
	status = m_visaHandle->configSerialParity(3);
	if (status) return status;
	status = m_visaHandle->write(m_tx, 1);
	if (status) return status;

	//change parity to space for writing data
	status = m_visaHandle->configSerialParity(4);
	if (status) return status;

	//compute crc
	if (wrByteCount < 0) length = static_cast<unsigned char>(data.size() + 1U);
	else length = wrByteCount + 1;
	crc = length;
	size_t index{ 1 };
	for (unsigned char el : data)
	{
		crc += el;
		//replace data in m_tx
		m_tx[index] = el;
		++index;
	}

	m_tx[0] = length;
	m_tx[index] = crc;
	//send data to the device:
	//if wrByteCount is negative, write all data from vector
	if (wrByteCount < 0) status = m_visaHandle->write(m_tx, length + 1);
	//if wrByteCount is specified, write only wrByteCount bytes
	else status = m_visaHandle->write(m_tx, wrByteCount);
	//return error if any
	if (status) return status;
	/*
	printf("written data: \n");
	for (int x{}; x < (length + 1); ++x)
	{
		printf("%02X ", m_tx[x]);
	}
	*/
	//writing is done, we start a loop to check for responses
	bool validResponseReceived{};	//flag will be set in case a valid response is received
	size_t wrIndex{};
	for (int i{}; i < 250; ++i) //do not try too many times to read from device
	{
		unsigned int bytesAtPort{};

		std::this_thread::sleep_for(std::chrono::milliseconds(2)); //try to read each 2ms until we receive a complete reply or timeout occurs
		status = m_visaHandle->getSerialBytesAtPort(bytesAtPort);
		if (status) break;

		if (bytesAtPort > 0)
		{	//some bytes are available for reading
			status = m_visaHandle->read(m_rx, bytesAtPort);
			if (status == -1073807254)	//parity error -1073807254
			{
				status = 0;	//delete the error
				if (m_rx[0] == 0xFF)	//0xFF is the replacement byte in case of parity error
				{
					unsigned int nonFFindex{}; // first index in data where 0xFF was NOT found
					for (; nonFFindex < bytesAtPort; ++nonFFindex)
					{
						if (m_rx[nonFFindex] != 0xFF) break;
					}
					for (unsigned int j{}; j < (bytesAtPort - nonFFindex); ++j)
					{
						if (wrIndex < respData.size()) respData[wrIndex] = m_rx[nonFFindex + j];
						else respData.push_back(m_rx[nonFFindex + j]);
						++wrIndex;
					}
				}
			}
			else	//no parity error
			{		//copy all read data to output vector
				for (unsigned int j{}; j < bytesAtPort; ++j)
				{
					if (wrIndex < respData.size())
					{	//respData vector has space
						respData[wrIndex] = m_rx[j];
					}
					else
					{	//respData vector has no space
						respData.push_back(m_rx[j]);
					}
					++wrIndex;
				}
			}
			//check if complete reply is received: 
			unsigned char recCS{};	//received checksum
			unsigned char calcCS{}; // calculated checksum 
			recCS = respData[respData[1] + 1];
			//compute checksum
			if (wrIndex >= 2) // check if at least 3 valid bytes were received
			{
				for (unsigned char j{}; j < respData[1]; ++j)
				{
					calcCS += respData[j + 1];
				}
				if (recCS == calcCS)
				{	// complete frame received
					validResponseReceived = true;
					respByteCount = respData[1] + 2;
					break;
				}
			}
		}
	}
	if (validResponseReceived) return status;
	else return -1;				//no valid response received in timeout
}

int StaccCommImp::close()
{
	return m_visaHandle->close();
}