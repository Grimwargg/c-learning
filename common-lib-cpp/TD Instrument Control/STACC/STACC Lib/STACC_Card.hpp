#pragma once

#include <vector>
#include <string>

using u8 = unsigned char;
using u16 = unsigned short int;

namespace td
{
    struct CardVersion
    {
        u8 majorVersNo{};
        u8 minorVersNo{};
        u8 revVersionNo{};
        u16 buildNo{};

        std::string locationName{};
        std::string buildDate{};
        std::string buildTime{};
    };

    class STACC_Card
    {
        private:

            u8 m_address{};
            u8 m_subaddress{};

        public:
            
            int getCardVersion(CardVersion& version);
            int resetCard();
            int getCardConfig(std::vector<u8> configData);
                
    };
}