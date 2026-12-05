// test.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <memory>
#include "..\Tree.hpp"

namespace tdtree
{
    class Parent
    {
    public:
        virtual void print()
        {
            std::cout << "parent!\n";
        }
    };

    class Child : public Parent
    {
    public:
        virtual void print() override
        {
            std::cout << "child!\n";
        }
    };

   
}


int main()
{
    std::cout << "tree test started!\n";
    tdtree::Parent parent{};
    parent.print();

    tdtree::Child child{};
    child.print();

    std::unique_ptr<tdtree::Parent> childPtr = std::make_unique<tdtree::Child>();
    childPtr->print();

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dis(1, 1'000'000);

    for (int x{}; x < 100 ; ++x)
    std::cout << dis(gen) << '\n';
    

    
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
