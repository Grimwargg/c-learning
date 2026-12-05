#include <iostream>
#include "tdZipper.hpp"

int main()
{
    td::Zipper* myZip = new td::Zipper();

    myZip->compressDirectory("D:\\temp2\\Excel\\Book1\\", "", td::zip_operation::create_new, true);
    return 0;
}