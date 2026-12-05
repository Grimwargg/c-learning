// TDTCP_test.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

#include "../TDTCP/TD_TCP.h"



int main()
{
    std::cout << "TCP client test started!\n";
    int status{};
    tdntw::TCP tcp{}; 
    status = tcp.openConnection("127.0.0.1", 6340);
    if (status) std::cout << "error at open connection: " << status << '\n';
    std::vector<unsigned char> tx{ 0xFF, 0xAA, 0x03, 0x77 };
    std::vector<unsigned char> rx(10, 0);
    int responseCount{};
    if (status == 0)
    {
        //tcp.writeData("abcd");
        tcp.writeData(tx);
        for (const auto byte : tx)
        {
            printf("%02X ", byte);
        }
        std::cout << std::endl;

        status = tcp.readData(rx, 4, 1000, responseCount);
        if (status) std::cout << "error at reading: " << status << '\n';
        std::cout << "response count: " << responseCount << '\n';
        for (size_t i{}; i < responseCount; ++i)
        {
            printf("%02X ", rx[i]);
        }
        std::cout << std::endl;

    }
    tcp.close();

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
