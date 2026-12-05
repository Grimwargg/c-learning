// CAN_Vector_test.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <thread>
#include "CAN_Vector.h"
#include <memory>

class TDCAN_Creator
{
public:
    virtual std::unique_ptr<TDCAN::CAN> createCAN() const = 0;
};

class TDCAN_Vector_Creator : public TDCAN_Creator
{
public:
    std::unique_ptr<TDCAN::CAN> createCAN() const override { return std::make_unique<TDCAN::CAN_Vector>(); }
};

int main()
{

    std::cout << "CAN vector started!\n";
    TDCAN::CAN_Vector CAN_COMM{}; 
    int err{};

    CAN_COMM.config(2, 1'000'000, 2'000'000);
    err = CAN_COMM.openInterface(0, 0);
    if (err) std::cout << "open error: " << err << '\n';

    TDCAN::DriverConfig driverConfig{};
    err = CAN_COMM.getDriverConfig(driverConfig);
    if (err) std::cout << "get config error: " << err << '\n';
    
    for (const auto& channelConfig : driverConfig.chSettings)
    {
        std::cout << channelConfig.name << ", hw type: " << static_cast<unsigned int>(channelConfig.hwType) << 
            ", hw index: "  << static_cast<unsigned int>(channelConfig.hwIndex) << ", ch index: " << static_cast<int>(channelConfig.chIndex) <<
            ", S/N: " << channelConfig.seriarNo << '\n';
    }

    TDCAN::FrameData txFrame{};
    txFrame.data = { 3, 255, 0, 0 };
    txFrame.dlc = 4U;
    txFrame.id = 0x100U;

    err = CAN_COMM.transmitFrame(txFrame);
    if (err) std::cout << "tx error: " << err << '\n';

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));  
    
    TDCAN::FrameData rxFrame{};
    bool rxFrameValid{};
    
    err = CAN_COMM.readFrame(rxFrame, rxFrameValid);
    if (err) std::cout << "rx error: " << err << '\n';
    if (!rxFrameValid) std::cout << "no response received!\n";
    
    std::cout << "rx size = " << rxFrame.data.size() << '\n';
    for (const auto& ch : rxFrame.data)
    {
        std::cout << ch << ' ';
    }
    std::cout << '\n';
    std::cout << "ID = " << rxFrame.id << " , dlc: " << rxFrame.dlc << '\n';
    
    CAN_COMM.closeInterface();

    
    TDCAN_Vector_Creator VectorCreator;
    std::unique_ptr<TDCAN::CAN> CAN{ VectorCreator.createCAN() };
    CAN->config(2, 1'000'000, 2'000'000);
    err = CAN->openInterface();
    if(err) std::cout << "open error: " << err << '\n';

    err = CAN->transmitFrame(txFrame);
    if (err) std::cout << "tx error: " << err << '\n';

    std::this_thread::sleep_for(std::chrono::milliseconds(1000)); 

    err = CAN->readFrame(rxFrame, rxFrameValid);
    if (err) std::cout << "rx error: " << err << '\n';
    if (!rxFrameValid) std::cout << "no response received!\n";

    for (const auto& ch : rxFrame.data)
    {
        std::cout << ch << ' ';
    }
    std::cout << '\n';
    std::cout << "ID = " << rxFrame.id << " , dlc: " << rxFrame.dlc << '\n';

    CAN->closeInterface();
    
    //return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
