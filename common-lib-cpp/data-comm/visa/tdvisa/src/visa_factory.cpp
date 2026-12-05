#include "visa_factory.hpp"
#include "ivi_visa.hpp"
#include <stdexcept>


namespace TDVISA
{
    std::unique_ptr<VISA> VISAFactory::create(VISAType type)
    {

        switch (type)
        {
            case VISAType::IVI_VISA:
            {
                return std::make_unique<TDVISA::IVI_VISA>();
                break;
            }

            case VISAType::FTDI_VISA:
            {
                // TODO
                throw std::invalid_argument("FTDI_VISA child class not implemented yet!");
                break;
            }

            default:
            {
                throw std::invalid_argument("Unknown VISA type");
            }
        }
    }
}
