#pragma once

#include "PCB Card.hpp"

namespace td
{
    class PCB_V5 : public PCB
    {
        public:

            PCB_V5();

            // virtual functions override

            int setIGN(lineState state=OFF) override;
    };
}
