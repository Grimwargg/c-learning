#include "stacc_comm.hpp"
#include "stacc_comm_imp.hpp"


//STACC_Comm::STACC_Comm(TDVISA::VISAType interfaceType)
//{
//    m_pStaccCommImp = new StaccCommImp(interfaceType);
//}

STACC_Comm::STACC_Comm(TDVISA::VISAType interfaceType)
{
    m_pStaccCommImp = new StaccCommImp(interfaceType);
}

STACC_Comm::~STACC_Comm()
{
    delete m_pStaccCommImp;
}

int STACC_Comm::open(std::string& resourceName, unsigned int baudrate)
{
    return m_pStaccCommImp->open(resourceName,baudrate);
}

int STACC_Comm::write(unsigned char address, const std::vector<unsigned char>& data, std::vector<unsigned char>& respData, int& respByteCount, int wrByteCount)
{
    return m_pStaccCommImp->write(address, data, respData, respByteCount, wrByteCount);
}

int STACC_Comm::close()
{
    return m_pStaccCommImp->close();
}



