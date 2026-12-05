#pragma once
#include "STACC_Card.hpp"

namespace td
{
    enum lineState: u8
    {
        OFF,
        ON,
    };

    class PCB : public STACC_Card
    {
        public:

            virtual int setIGN(lineState state = OFF) = 0;
            virtual int setKL30P(lineState state = OFF) = 0;
            virtual int setKL30S(lineState state = OFF) = 0;
            virtual int setKL30V(lineState state = OFF) = 0;
    };
}