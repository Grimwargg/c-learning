#include <iostream>
#include <fstream>

#include "XLSXDoc.hpp"

using namespace rapidxml;


// This example demonstrates how to use the XLSX document generation API.

int main()
{
    try
    {
        // Creates several cells with different types of values

        td::XLSXCell cell1{ "A1", "This is a string cell" };        // String cell
        td::XLSXCell cell2{ "A2", 13456 };                          // Integer cell
        td::XLSXCell cell3{ "B3", 345.21 };                         // Floating-point cell
        td::XLSXCell cell4{ "E4", true };                           // Boolean cell
        td::XLSXCell cell5{ "E5", "Fail2" };                        // String cell
        td::XLSXCell cell6{ "D5", "Pass" };                         // String cell

        // Create the XLSX document instance
        std::unique_ptr<td::XLSXDoc> doc = std::make_unique<td::XLSXDoc>();

        // Initialize the document and specify the output path
        doc->create("d:\\temp2\\Excel\\FinalDoc.zip");

        // Get reference to the workbook to handle it
        td::XLSXWorkbook& workbook = doc->getWorkBook();

        // Add two worksheets to the workbook
        td::XLSXWorksheet& sheet1 = workbook.addWorksheet("TestSheet1");
        td::XLSXWorksheet& sheet2 = workbook.addWorksheet("TestSheet2");

        // Add various cells into the sheet1
        sheet1.addCell(cell1);
        sheet1.addCell(cell2);
        sheet1.addCell(cell3);
        sheet1.addCell(cell4);
        sheet1.addCell(cell5);
        sheet1.addCell(cell6);

        // Save and close the document
        doc->save();
        doc->close();

    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}