#pragma once

#include "tdvisa.hpp"
#include <memory>

namespace TDVISA
{
    // Factory class to create VISA instances
    class VISAFactory
    {
    	public:
    		static std::unique_ptr<VISA> create(VISAType type);
    };
}
