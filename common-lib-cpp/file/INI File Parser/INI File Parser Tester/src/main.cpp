#include <iostream>
#include "core/logger.h"

int main()
{   
    int x{0};

    TD_ERROR(42);
    TD_ERROR(42,"This is an error code!", 1.3f);
    TD_WARN(42, "This is an warning message!");
    TD_INFO(42, "This is an info message!");
    TD_DEBUG(42, "This is a debug message!");

    std::cin>>x;
    return 0;
}