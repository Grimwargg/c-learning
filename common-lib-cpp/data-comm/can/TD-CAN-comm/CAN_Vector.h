#pragma once
#include "TD_CAN.h"
#include <Windows.h>    //needed by vxlapi.h
#include "vxlapi.h"
#include <vector>
#include <string>

namespace TDCAN
{
    struct ChSettings
    {
        std::string name{};
        unsigned char hwType{};
        unsigned char hwIndex{};
        unsigned char hwChannel{};
        unsigned char chIndex{};
        unsigned int seriarNo{};
    };

    struct DriverConfig
    {   
        unsigned int dllVersion{};
        unsigned int chCount{};
        std::vector<ChSettings> chSettings{};
    };

	class CAN_Vector : public CAN
	{
    private:
        XLevent m_frame{};
        XLcanTxEvent m_txFrameFD{}; //used only for FD
        XLcanRxEvent m_rxFrameFD{}; //used only for FD
        unsigned char m_hwType{};
        unsigned char m_hwIndex{};
        unsigned char m_hwChannel{};
        unsigned long long m_chMask{}; //64bit
        long m_portHandle{};

        int openDriver();
        int openChannel();
        int setBitrate(unsigned long bitrate) const;
        int setFDBitrate(unsigned long IdBr, unsigned long dataBr) const;
        std::string getError(int errCode) const;
	public:
        int getDriverConfig(DriverConfig& driverCfg, bool includeVirtual = false);
        virtual int openInterface(int hwIndex = 0, int chIndex = 0) override;
        
        virtual int transmitFrame(TDCAN::FrameData& frameData) override; 
        virtual int readFrame(TDCAN::FrameData& frameData, bool& frameValid) override;
        virtual int closeInterface() override;
	};



};

