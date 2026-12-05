#include <iostream>
#include "STACC_Comm.hpp"


int main()
{
    int status{};
    std::string interface{ "ASRL7::INSTR" };

    try
    {
        // Create STACC instance
        STACC_Comm stacc{ TDVISA::VISAType::IVI_VISA };

        std::cout << "STACC communication test started!\n";

        status = stacc.open(interface);

        if (status) std::cout << "error at configuring: " << status << '\n';

        std::vector<unsigned char> tx{ 0x01 };
        std::vector<unsigned char> rx(50, 0);
        int respCount{};

        status = stacc.write(0x0A, tx, rx, respCount);

        if (status) std::cout << "error at writing: " << status << '\n';
        else std::cout << "return count: " << respCount << '\n';

        for (size_t i{}; i < respCount; ++i)
        {
            printf("%02X ", rx[i]);
        }

        std::cout << '\n';

        status = stacc.close();
        if (status) std::cout << "error at closing: " << status << '\n';

        system("pause");

    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        system("pause");
    }
}