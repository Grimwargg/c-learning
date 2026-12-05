#include "CAN_Vector.h"


int TDCAN::CAN_Vector::openDriver()
{
    //int16_t status = xlOpenDriver();
    return xlOpenDriver();
    
}


int TDCAN::CAN_Vector::openChannel()
{
    m_chMask = xlGetChannelMask(m_hwType, m_hwIndex, m_hwChannel); 
    char name[5] = { 'u', 's', 'e', 'r', static_cast<char>(0) };
    unsigned int interfaceVrs{ (CAN::m_protocol == 0) ? 3U : 4U };
    const unsigned int rxQueueSize{16384U};
    int status{ xlOpenPort(&m_portHandle, name, m_chMask, &m_chMask, rxQueueSize, interfaceVrs, 1) };
    if (status) return status;

    status = xlCanSetChannelMode(m_portHandle, m_chMask, 1, 0);  

    return status;
}

int TDCAN::CAN_Vector::setBitrate(unsigned long bitrate) const
{
    return xlCanSetChannelBitrate(m_portHandle, m_chMask, bitrate);
}

int TDCAN::CAN_Vector::setFDBitrate(unsigned long IdBr, unsigned long dataBr) const
{
    XLcanFdConf FD_Conf{};
    FD_Conf.arbitrationBitRate = IdBr;
    FD_Conf.dataBitRate = dataBr;
    FD_Conf.sjwAbr = 1;
    FD_Conf.tseg1Abr = 59;
    FD_Conf.tseg2Abr = 20;
    FD_Conf.sjwDbr = 1;
    FD_Conf.tseg1Dbr = 29;
    FD_Conf.tseg2Dbr = 10;
    return xlCanFdSetConfiguration(m_portHandle, m_chMask, &FD_Conf);
}

std::string TDCAN::CAN_Vector::getError(int errCode) const
{
    return xlGetErrorString(static_cast<short>(errCode));
}

int TDCAN::CAN_Vector::getDriverConfig(TDCAN::DriverConfig& driverCfg, bool includeVirtual)
{
    XLdriverConfig XLDriverCfg{}; 
    int status{};
    
    status = xlGetDriverConfig(&XLDriverCfg);
    if (status) return status;

    driverCfg.chCount = XLDriverCfg.channelCount;
    driverCfg.dllVersion = XLDriverCfg.dllVersion; 
    const unsigned int maxNoOfChannels{ 64 };
    for (unsigned int i{}; ((i < XLDriverCfg.channelCount) && (i < maxNoOfChannels)); ++i)
    {
        if ((!(XLDriverCfg.channel[i].hwType == 1)) || includeVirtual)
        {   // include virtual channels only if "includeVirtual" is true 
            if (i < driverCfg.chSettings.size())
            {   //current i < vector size => we can replace
                driverCfg.chSettings[i] = { XLDriverCfg.channel[i].name, 
                    XLDriverCfg.channel[i].hwType,  
                    XLDriverCfg.channel[i].hwIndex, 
                    XLDriverCfg.channel[i].hwChannel,
                    XLDriverCfg.channel[i].channelIndex,
                    XLDriverCfg.channel[i].serialNumber };
            }
            else
            {   //current i >= vector size => we need to push_back
                driverCfg.chSettings.emplace_back(XLDriverCfg.channel[i].name,
                    XLDriverCfg.channel[i].hwType,
                    XLDriverCfg.channel[i].hwIndex,
                    XLDriverCfg.channel[i].hwChannel,
                    XLDriverCfg.channel[i].channelIndex,
                    XLDriverCfg.channel[i].serialNumber);
            }
        }
    }
    return 0; 
}

int TDCAN::CAN_Vector::openInterface(int hwIndex, int chIndex)
{
    //driverConfig driverCfg{};
    XLdriverConfig XLdriverCfg{}; 
    int status = this->openDriver();
    
    if (status) return status;

    //auto [drvCfgStatus, dllVrs, noOfChannels, chStg] = this->getDriverConfig();
    TDCAN::DriverConfig TDdriverConfig{};
    status = this->getDriverConfig(TDdriverConfig);
    if (status) return status;
    
    status = -1;
    for (const auto& x : TDdriverConfig.chSettings)//take each channel setting
    {
        if ((x.hwChannel == hwIndex) && (x.hwIndex == chIndex)) //check if current channel matches the specified indexes
        {
            m_hwType = x.hwType; 
            m_hwIndex = x.hwIndex; 
            m_hwChannel = x.hwChannel;
            status = 0;//set error to 0 because we found the indexes
            break;//stop the for loop since we found the requested indexes
        }
        if (status) return status;
    }

    status = this->openChannel();
    if (status) return status;
   
    if (CAN::m_protocol == 0) status = this->setBitrate(CAN::m_baud);
    else status = this->setFDBitrate(CAN::m_baud, CAN::m_fd_baud);
    if (status) return status;

    status = xlCanFlushTransmitQueue(m_portHandle, m_chMask);
    if (status) return status;

    //read any bytes from buffer
    //std::vector<unsigned char> rx(64, 0);
    TDCAN::FrameData rxFrame{ 0, false, 0, {64, 0} };
    bool rxFrameValid{};
    this->readFrame(rxFrame, rxFrameValid); 

    status = xlActivateChannel(m_portHandle, m_chMask, 1, 0);
    if (status) return status;

    this->readFrame(rxFrame, rxFrameValid);
    return status;

    //read any bytes from buffer
}

int TDCAN::CAN_Vector::transmitFrame(TDCAN::FrameData& frameData)
{
    int status{};
    unsigned int msgCount{ 1 };
    unsigned int pMsgCntSent{ 0 }; //used only for FD
    
    
    if (TDCAN::CAN::m_protocol > 0)
    {   //CAN FD
        //#define XL_CAN_EV_TAG_TX_MSG   ((unsigned short)0x0440)
        constexpr unsigned short FD_tag{ 0x440 };
        m_txFrameFD.tag = FD_tag;
        m_txFrameFD.tagData.canMsg.canId = (frameData.extId) ? 
            ((frameData.id & 0x1FFFFFFFU) | 0x80000000U) : (frameData.id & 0x1FFFFFFFU); 
        // to be used with XLcanTxEvent::XL_CAN_TX_MSG::msgFlags
        //#define XL_CAN_TXMSG_FLAG_EDL                0x0001    // extended data length
        //#define XL_CAN_TXMSG_FLAG_BRS                0x0002    // baud rate switch
        //#define XL_CAN_TXMSG_FLAG_RTR                0x0010    // remote transmission request
        //#define XL_CAN_TXMSG_FLAG_HIGHPRIO           0x0080    // high priority message - clears all send buffers - then transmits
        //#define XL_CAN_TXMSG_FLAG_WAKEUP             0x0200    // generate a wakeup message
        m_txFrameFD.tagData.canMsg.msgFlags = 3U;// EDL | BRS 
        m_txFrameFD.tagData.canMsg.dlc = (frameData.dlc <= 64) ? frameData.dlc : 64; 
        //frameFD.tagData.canMsg.data[0] = 0;
        for (size_t i{}; (i < m_txFrameFD.tagData.canMsg.dlc) && (i < frameData.data.size()); ++i)
        {
            m_txFrameFD.tagData.canMsg.data[i] = frameData.data[i];
        }
        status = xlCanTransmitEx(m_portHandle, m_chMask, msgCount, &pMsgCntSent, &m_txFrameFD);
    }
    else
    {   //CAN 2.0
        m_frame.tag = 10;   //XL_TRANSMIT_MSG
        m_frame.tagData.msg.id = (frameData.extId) ? 
            ((frameData.id & 0x1FFFFFFFU) | 0x80000000U) : (frameData.id & 0x1FFFFFFFU);
        m_frame.tagData.msg.flags = 0;
        m_frame.tagData.msg.dlc = (frameData.dlc <= 8) ? frameData.dlc : 8;
        for (size_t i{}; (i < m_frame.tagData.msg.dlc) && (i < frameData.data.size()); ++i)
        {
            m_frame.tagData.msg.data[i] = frameData.data[i];
        }
      
        status = xlCanTransmit(m_portHandle, m_chMask, &msgCount, &m_frame);
    }
    
    return status;
    
}

int TDCAN::CAN_Vector::readFrame(TDCAN::FrameData& frameData, bool& frameValid)
{
    /*  COMMON AND CAN EVENTS (value of tag):
        XL_NO_COMMAND = 0,
        XL_RECEIVE_MSG = 1,
        XL_CHIP_STATE = 4,
        XL_TRANSCEIVER = 6,
        XL_TIMER = 8,
        XL_TRANSMIT_MSG = 10,
        XL_SYNC_PULSE = 11,
        XL_APPLICATION_NOTIFICATION = 15
        */

    /*
    struct FrameData
	{
		unsigned int id{};
		bool extId{};
		unsigned int dlc{};
		std::vector<unsigned char> data{};
	};
    */

    /*
    // CAN/CAN-FD event tags 
    // Rx
    #define XL_CAN_EV_TAG_RX_OK     ((unsigned short)0x0400)
    */
    unsigned int noOfFrames{ 1 };
    int status{};

    size_t pushStartIndex{}; //this will be (the last replaced index + 1) or 0 if no replacing was done
    size_t readFrameDLC{};
    size_t noOfPushBacks{};
    
    size_t maxDLC{ 64U };
    frameValid = false;

    if (TDCAN::CAN::m_protocol == 0) 
    {   //CAN 2.0
        do
        {
            status = xlReceive(m_portHandle, &noOfFrames, &m_frame);

        } while ((status == 0) && (m_frame.tag != 1));
        if (status)
        {
            if (status == 10) return 0; //buffer is empty => return no error but frameValid = false           
            else return status; //error at executing xlReceive       
        }

        readFrameDLC = static_cast<size_t>(m_frame.tagData.msg.dlc);

        
        for (size_t i{}; (i < frameData.data.size()) && (i < readFrameDLC) && (i < maxDLC); ++i) 
        {   //replace the existing data from the vector
            frameData.data[i] = m_frame.tagData.msg.data[i];
            pushStartIndex = i + 1;
        }

        if (readFrameDLC > frameData.data.size())
        {   //there is data that has to be added to the vector
            //calculate the number of pushbacks needed
            noOfPushBacks = readFrameDLC - frameData.data.size(); 
            for (size_t i{}; i < noOfPushBacks; ++i)
            {
                frameData.data.push_back(m_frame.tagData.msg.data[pushStartIndex + i]);
            }
        }
        frameData.dlc = readFrameDLC; 
        frameData.id = m_frame.tagData.msg.id & 0x1FFFFFFFU;      
        frameData.extId = (m_frame.tagData.msg.id & 0x80000000U) != 0U;
        frameValid = true;
    }
    else
    {   //CAN FD
        do
        {
            status = xlCanReceive(m_portHandle, &m_rxFrameFD);
        } while ((status == 0) && (m_rxFrameFD.tag != 0x400U));
        if (status)
        {
            if (status == 10) return 0; //buffer is empty => return no error but frameValid = false           
            else return status; //error at executing xlReceive       
        }

        readFrameDLC = static_cast<size_t>(m_rxFrameFD.tagData.canRxOkMsg.dlc);
        if (readFrameDLC > 8)
        {
            switch (readFrameDLC)
            {
            case 9: readFrameDLC = 12U; break;
            case 10: readFrameDLC = 16U; break;
            case 11: readFrameDLC = 20U; break;
            case 12: readFrameDLC = 24U; break;
            case 13: readFrameDLC = 32U; break;
            case 14: readFrameDLC = 48U; break;
            case 15: readFrameDLC = 64U; break;
            default: readFrameDLC = 64U; break;
            }
        }

        for (size_t i{}; (i < frameData.data.size()) && (i < readFrameDLC) && (i < maxDLC); ++i)
        {   //replace the existing data from the vector
            frameData.data[i] = m_rxFrameFD.tagData.canRxOkMsg.data[i];
            pushStartIndex = i + 1;
        }

        if (readFrameDLC > frameData.data.size())
        {   //there is data that has to be added to the vector
            //calculate the number of pushbacks needed
            noOfPushBacks = readFrameDLC - frameData.data.size();
            for (size_t i{}; i < noOfPushBacks; ++i)
            {
                frameData.data.push_back(m_rxFrameFD.tagData.canRxOkMsg.data[pushStartIndex + i]);
            }
        }
        frameData.dlc = readFrameDLC;
        frameData.id = m_rxFrameFD.tagData.canRxOkMsg.canId & 0x1FFFFFFFU; 
        frameData.extId = (m_rxFrameFD.tagData.canRxOkMsg.canId & 0x80000000U) != 0U;
        frameValid = true;
    }

    return status;
}

int TDCAN::CAN_Vector::closeInterface()
{
    int16_t status = xlDeactivateChannel(m_portHandle, m_chMask);
    status = xlClosePort(m_portHandle);
    return status;
}
