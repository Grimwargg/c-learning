#include <iostream>
#include <thread>

#include "visa_factory.hpp"

int main()
{
    int status{};    
    std::vector<TDVISA::deviceData> deviceList{};
    std::unique_ptr<TDVISA::VISA> visaHandle{ nullptr };

    try
    {   
        // Create IVI_VISA instance
        visaHandle = TDVISA::VISAFactory::create(TDVISA::VISAType::IVI_VISA);
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        std::cin.get();
    }

    visaHandle->getSerialInterfaces(deviceList);

    for (const auto& device : deviceList)
    {
        std::cout << "Interface name: \"" << device.m_name << "\" , descr: \"" << device.m_descr << "\"\n";
    }

    status = visaHandle->open("ASRL7::INSTR");
    if (status) std::cout << "error at open: " << status << '\n';

    status = visaHandle->configSerial(1'000'000, 8, 0, 3, 10, 2000, false, 0x0A);
    if (status) std::cout << "error at config: " << status << '\n';

    status = visaHandle->configSerialReplaceChar(0xFF);
    if (status) std::cout << "error at replacing serial char: " << status << '\n';

    std::vector<unsigned char> txAddress{ 0x0A };
    std::vector<unsigned char> txData{ 0x02, 0x01, 0x03 };
    status = visaHandle->write(txAddress, 1);
    if (status) std::cout << "error at writing address: " << status << '\n';

    status = visaHandle->configSerialParity(4);
    if (status) std::cout << "error at setting parity: " << status << '\n';

    status = visaHandle->write(txData, 3);
    if (status) std::cout << "error at writing data: " << status << '\n';


    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    unsigned int bytesAtPort{};
    visaHandle->getSerialBytesAtPort(bytesAtPort);
    std::cout << "available bytes for reading: " << bytesAtPort << '\n';

    //initialize a vector of 50 elements all set to 0:
    std::vector<unsigned char> rxAddr{ 7 };
    std::vector<unsigned char> rx(50, 0);

    status = visaHandle->read(rxAddr, 1);
    if (status) std::cout << "error at reading address: " << status << '\n';

    printf("read address is: %02X\n", rxAddr[0]);

    status = visaHandle->configSerialParity(4);
    if (status) std::cout << "error at changing parity: " << status << '\n';

    status = visaHandle->read(rx, 40);
    if (status) std::cout << "error at reading data: " << status << '\n';
    std::cout << "rx size is: " << rx.size() << '\n';
    std::cout << "rxAddr size is: " << rxAddr.size() << '\n';

    for (const auto& element : rx)
    {//print the rx vector
        //std::cout << static_cast<unsigned int>(element) << ' ';
        printf("%02X ", element);
    }
    std::cout << '\n';

    visaHandle->close();

    std::cin.get();
    
    return 0;
}