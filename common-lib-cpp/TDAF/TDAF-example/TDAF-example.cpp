// TDAF-example.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <memory>
#include "../Actor.h"

///////////////////////////////////////////////////Daemon actor/////////////////////////////////////////////////////////
class Daemon;
class DaemonNested;
class Increment1msg : public TD_AF_Message
{
public:
    Increment1msg()
    {
        std::cout << "Increment1msg class constructed!\n";
    }
    ~Increment1msg()
    {
        std::cout << "Increment1msg class destructed!\n";
    }
    int execute(tdaf::Actor* actor) override;
};


class Daemon : public tdaf::Actor
{
    DaemonNested* mNested{};
    ActorMessageQueue* mNestedQueue{};
    int m_private1{};
    int m_private2{};

public:
    Daemon(int a, int b) : m_private1{ a }, m_private2{ b }
    {
        std::cout << "Daemon constructed!(" << m_private1 << ", " << m_private2 << ")\n";
    }
    void increment1()
    {
        m_private1++;
        std::cout << "increment called: value = " << m_private1 << '\n';
    }
    void sendIncrement1()
    {
        /*static increment1msg sendMessage;
        static increment1msg* incrementMessagePtr = &sendMessage;*/
        Increment1msg* incrementMessagePtr = { new Increment1msg };
        tdaf::Actor::sendMessage(incrementMessagePtr);
    }

    void launchNested();
};

int Increment1msg::execute(tdaf::Actor* actor)
{
    Daemon* actorD = dynamic_cast<Daemon*>(actor);
    actorD->increment1();
    return 0;
}
///////////////////////////////////////////////////////DaemonNested actor/////////////////////////////////////////////
class DaemonNested;
class DaemonNestedSpeak : public TD_AF_Message
{
public:
    DaemonNestedSpeak()
    {
        std::cout << "DaemonNestedSpeak class constructed!\n";
    }
    ~DaemonNestedSpeak()
    {
        std::cout << "DaemonNestedSpeak class destructed!\n";
    }
    int execute(tdaf::Actor* actor) override;


};

class DaemonNested : public tdaf::Actor
{
    TD_AF_Message* mSpeakMessage{};
public:
    DaemonNested()
    {
        mSpeakMessage = new DaemonNestedSpeak;
        std::cout << "DaemonNested actor constructed!\n";
    }
    ~DaemonNested()
    {
        std::cout << "DaemonNested actor destructed\n";
        delete mSpeakMessage;
    }
    void speak()
    {
        std::cout << "Daemon nested speaked!\n";
    }
    void sendSpeak()
    {
        tdaf::Actor::sendMessage(mSpeakMessage);
    }
};

int DaemonNestedSpeak::execute(tdaf::Actor* actor)
{
    (dynamic_cast<DaemonNested*>(actor))->speak();
    return 0;
}
void Daemon::launchNested()
{
    mNested = new DaemonNested;
    tdaf::Actor::launchNestedActor(mNested); 
}
int main()
{
    std::cout << "Program started!\n";
    /*Daemon daemon(3, 7);
    daemon.launchRootActor();
    daemon.sendIncrement1();
    daemon.sendStopMessage();
    std::this_thread::sleep_for(std::chrono::milliseconds(5000));*/
    auto daemon{ std::make_unique<Daemon>(0, 7) };
    //auto daemonNestedPtr{ std::make_unique<DaemonNested>() };
    daemon->launchActorAsRoot();
    //daemonNestedPtr->launchActorAsRoot();
    daemon->sendIncrement1();
    //daemon->sendIncrement1();
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    //daemon->sendStopMessage();
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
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
