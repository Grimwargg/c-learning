#include "ivi_visa.hpp"

TDVISA::IVI_VISA::~IVI_VISA()
{
    if (m_refOpened) this->close();
}

int TDVISA::IVI_VISA::open(const std::string& name)
{
    int status{};
    status = viOpenDefaultRM(&m_defaultRM);
    if (status) return status;

    status = viOpen(m_defaultRM, name.c_str(), VI_NULL, VI_NULL, &m_instr);
    if (status == 0) m_refOpened = true;    //set flag if connection succeeded
    return status;

}


int TDVISA::IVI_VISA::getSerialInterfaces(std::vector<TDVISA::deviceData>& interfaces) const
{

    ViStatus status;
    ViSession defaultRM;
    ViSession instr;
    ViChar rsrcName[VI_FIND_BUFLEN];
    ViChar intfDesc[VI_FIND_BUFLEN];
    ViUInt32 retCount;
    ViFindList flist;

    if (interfaces.size() != 0) interfaces.clear(); //clear the vector if not empty

    status = viOpenDefaultRM(&defaultRM);
    if (status < VI_SUCCESS)
    {
        /* Error Initializing VISA...exiting */
        return -1;
    }

    status = viFindRsrc(defaultRM, "ASRL?*INSTR", &flist, &retCount, rsrcName);
    while (retCount--)
    {

        status = viOpen(defaultRM, rsrcName, VI_NULL, VI_NULL, &instr);
        if (status < VI_SUCCESS)
        {   //could not open the resource
            //printf("Could not open %s, status = 0x%08lX\n", rsrcName, status);

        }
        else
        {
            status = viGetAttribute(instr, VI_ATTR_INTF_INST_NAME, intfDesc);
            //printf("Resource %s, Description %s\n", rsrcName, intfDesc);
            //interfaces.emplace_back(rsrcName, intfDesc); 

            if (status == 0)
            {
                bool descNullTerminated{ false };
                for (int i{}; i < 255; ++i)
                {   //check if description ends with null
                    if (intfDesc[i] == 0)
                    {
                        descNullTerminated = true;
                        break;
                    }
                }

                bool nameNullTerminated{ false };
                for (int i{}; i < 255; ++i)
                {   //check if name ends with null
                    if (rsrcName[i] == 0)
                    {
                        nameNullTerminated = true;
                        break;
                    }
                }
                if (descNullTerminated && nameNullTerminated)
                    interfaces.push_back({ rsrcName, intfDesc });
            }
            status = viClose(instr);
        }

        status = viFindNext(flist, rsrcName);

    }
    viClose(flist);
    viClose(defaultRM);
    return 0;
}

int TDVISA::IVI_VISA::configSerial(unsigned int baudrate, unsigned short dataBits, unsigned short flowControl,
    unsigned short parity, unsigned short stopBits, unsigned int timeout,
    bool enableReadTermChar, unsigned char termChar)
{
    int status{};
    status = this->configSerialBaud(baudrate);
    if (status) return status;

    status = this->configSerialDataBits(dataBits);
    if (status) return status;

    status = this->configSerialFlowCtrl(flowControl);
    if (status) return status;

    status = this->configSerialParity(parity);
    if (status) return status;

    status = this->configSerialStopBits(stopBits);
    if (status) return status;

    status = this->configSerialTimeout(timeout);
    if (status) return status;

    return this->configSerialTerminateRead(enableReadTermChar, termChar);

}

int TDVISA::IVI_VISA::configSerialBaud(unsigned int baudrate)
{
    return viSetAttribute(m_instr, VI_ATTR_ASRL_BAUD, baudrate);
}

int TDVISA::IVI_VISA::configSerialDataBits(unsigned short dataBits)
{
    /*if ((dataBits >= 5) && (dataBits <= 8))
    {
        return viSetAttribute(m_instr, VI_ATTR_ASRL_DATA_BITS, dataBits);
    }
    else return -1;
    */

    return viSetAttribute(m_instr, VI_ATTR_ASRL_DATA_BITS, dataBits);
}

int TDVISA::IVI_VISA::configSerialFlowCtrl(unsigned short flowControl)
{
    /*if ((flowControl >= 0) && (flowControl <= 4))
        return viSetAttribute(m_instr, VI_ATTR_ASRL_FLOW_CNTRL, flowControl);
    else return -1;
    */
    return viSetAttribute(m_instr, VI_ATTR_ASRL_FLOW_CNTRL, flowControl);

}

int TDVISA::IVI_VISA::configSerialParity(unsigned short parity)
{
    return viSetAttribute(m_instr, VI_ATTR_ASRL_PARITY, parity);
}

int TDVISA::IVI_VISA::configSerialTimeout(unsigned int timeout)
{
    return viSetAttribute(m_instr, VI_ATTR_TMO_VALUE, timeout);
}

int TDVISA::IVI_VISA::configSerialStopBits(unsigned short stopBits)
{
    return viSetAttribute(m_instr, VI_ATTR_ASRL_STOP_BITS, stopBits);
}

int TDVISA::IVI_VISA::configSerialTerminateRead(bool enableTermChar, unsigned char termChar)
{
    int status{};
    if (enableTermChar)
    {
        status = viSetAttribute(m_instr, VI_ATTR_ASRL_END_IN, VI_ASRL_END_TERMCHAR);
        if (status) return status;
        status = viSetAttribute(m_instr, VI_ATTR_TERMCHAR, termChar);
    }
    else
    {
        status = viSetAttribute(m_instr, VI_ATTR_ASRL_END_IN, VI_ASRL_END_NONE);
    }
    return status;
}

int TDVISA::IVI_VISA::configSerialReplaceChar(unsigned char replaceChar)
{
    return viSetAttribute(m_instr, VI_ATTR_ASRL_REPLACE_CHAR, replaceChar);
}

int TDVISA::IVI_VISA::getSerialBytesAtPort(unsigned int& bytesAtPort)
{
    viGetAttribute(m_instr, VI_ATTR_ASRL_AVAIL_NUM, &bytesAtPort);
    return 0;
}

int TDVISA::IVI_VISA::write(std::vector<unsigned char>& data, int count, bool async)
{
    unsigned int wrCount = (count < 0) ? static_cast<unsigned int>(data.size()) : count;
    unsigned long returnedCount{};
    if (async)
    {
        return viWriteAsync(m_instr, data.data(), wrCount, &returnedCount);
    }
    else
    {
        return viWrite(m_instr, data.data(), wrCount, &returnedCount);
    }
}

int TDVISA::IVI_VISA::read(std::vector<unsigned char>& data, int noOfBytesToRead, bool async)
{
    /*
        viRead
        
        Parameters
        Name        Direction	Description
        vi          IN          Unique logical identifier to a session.
        buf         OUT         Location of a buffer to receive data from device.
        count       IN          Number of bytes to be read.
        retCount    OUT         Number of bytes actually transferred.
        
        C Syntax
        ViStatus viRead(ViSession vi, ViPBuf buf, ViUInt32 count, ViPUInt32 retCount)
        
        Return Values
        
        Completion Codes        Description
        VI_SUCCESS              The operation completed successfully and the END indicator was received (for interfaces that have END indicators). This completion code is returned                                 regardless of whether the termination character is received or the number of bytes read is equal to count.
        
        VI_SUCCESS_TERM_CHAR    The specified termination character was read but no END indicator was received. This completion code is returned regardless of whether the number of bytes                          read is equal to count.
        
        VI_SUCCESS_MAX_CNT      The number of bytes read is equal to count. No END indicator was received and no termination character was read.
    */

    //make sure there is enough space in data vector

    if (noOfBytesToRead < 1) return -1;
    if (data.size() < noOfBytesToRead) data.resize(noOfBytesToRead);
    unsigned long returnedCount{};
    unsigned long jobId{};
    int status{};

    if (async)
    {
        status = viReadAsync(m_instr, data.data(), noOfBytesToRead, &jobId);
    }
    else
    {
        status = viRead(m_instr, data.data(), noOfBytesToRead, &returnedCount);
    }
    if ((status == VI_SUCCESS_TERM_CHAR) || (status == VI_SUCCESS_MAX_CNT)) status = 0;//this are just warnings
    return status;
}

int TDVISA::IVI_VISA::close()
{
    int status1 = viClose(m_instr);
    int status2 = viClose(m_defaultRM);
    m_refOpened = false;
    return (status1) ? status1 : status2;

}
