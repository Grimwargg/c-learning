// TD_IniFileTester.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "TD_IniWriter.hpp"
#include "TD_IniReader.hpp"

int main()
{
    std::cout << "TD_IniFile lib tester started!\n";
    
    /*tdini::TD_IniWriter iniWriter("D:\\Temp\\example.ini");
    iniWriter.writeBool("gen", "user", false);
    iniWriter.writeString("specific", "name", "Popescu");
    iniWriter.writeString("specific", "prenume", "Marin");
    iniWriter.writeDouble("numeric", "double1", 0.0014);
    iniWriter.writeDouble("numeric", "double2", 10.0);
    iniWriter.writeDouble("numeric", "double3", 3.14);
    iniWriter.writeInt("numeric", "int1", 7);
    iniWriter.writeInt("numeric", "int2", -51);
    iniWriter.writeInt("numeric", "int3", 119023);*/
    
    //adding additional key in a file should keep the old keys and section intact
    //iniWriter.writeBool("new section", "new value", true);
    

    
    //tdini::TD_IniReader iniReader("D:\\Temp\\LabVIEW.ini");

    tdini::TD_IniReader iniReader("D:\\Temp\\example.ini");
    std::cout << iniReader.readBool("LabVIEW", "ModernBD").second << ", error: " << iniReader.readBool("LabVIEW", "ModernBD").first << '\n';
    std::vector<std::string> sections{ iniReader.getSections() };

    for (const auto& section : sections)
    {
        std::cout << '[' + section + ']' + '\n';
        std::vector<std::string> keys{ iniReader.getKeyNames(section) };
        for (const auto& key : keys)
        {
            std::cout << key << " = " << iniReader.getKeyValue(section, key).second << '\n';
        }
        std::cout << '\n';
    }

    

    
    
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
