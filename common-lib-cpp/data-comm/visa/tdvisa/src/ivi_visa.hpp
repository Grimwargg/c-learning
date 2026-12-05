#pragma once

#include "tdvisa.hpp"
#include "visa.h"

namespace TDVISA
{
    class IVI_VISA : public TDVISA::VISA
    {
        //ViStatus m_status;
        ViSession m_defaultRM{};
        ViSession m_instr{};
        ViChar m_rsrcName[VI_FIND_BUFLEN] = {'\0'};
        ViChar m_intfDesc[VI_FIND_BUFLEN] = {'\0'};
        ViUInt32 m_retCount{};
        ViFindList m_flist{};
        bool m_refOpened{};         //flag will be set if interface is open

        public:

            ~IVI_VISA();
            int open(const std::string& name) override;

            virtual int getSerialInterfaces(std::vector<TDVISA::deviceData>& interfaces) const override;


            int configSerial(unsigned int baudrate, unsigned short dataBits, unsigned short flowControl,
            unsigned short parity, unsigned short stopBits, unsigned int timeout, bool enableReadTermChar, unsigned char termChar) override;

            virtual int configSerialBaud(unsigned int baudrate) override;
            virtual int configSerialDataBits(unsigned short dataBits) override;
            //flow control 0 - none, 1 - XON_XOFF, 2 - RTS_CTS, 4 - DTR_DSR
            virtual int configSerialFlowCtrl(unsigned short flowControl) override;
            //parity 0 - none, 1 - odd, 2 - even, 3 - mark, 4 - space
            virtual int configSerialParity(unsigned short parity) override;
            virtual int configSerialTimeout(unsigned int timeout) override;
            //stop bits one - 10, one5 - 15, two - 20
            virtual int configSerialStopBits(unsigned short stopBits) override;
            virtual int configSerialTerminateRead(bool enableTermChar, unsigned char termChar) override;
            //specifies the character to be used to replace incoming characters that arrive with errors (such as parity error)
            virtual int configSerialReplaceChar(unsigned char replaceChar) override;

            //reads available bytes at serial port
            virtual int getSerialBytesAtPort(unsigned int& bytesAtPort) override;
            //writes count bytes or all available data if count is < 0
            virtual int write(std::vector<unsigned char>& data, int count = -1, bool async = false) override;
            virtual int read(std::vector<unsigned char>& data, int noOfBytesToRead, bool async = false) override;

            virtual int close() override;
    };
}
