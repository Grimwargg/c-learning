#pragma once

namespace td
{
    class STACC_Card;     // forward declaration of the STACC implementation class

    class STACC
    {
        public:

            STACC();
            ~STACC();

        private:
        
            STACC_Card* m_pSTACC_Card{ nullptr };     // pointer to the implementation
    };

}