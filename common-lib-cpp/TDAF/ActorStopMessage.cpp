#include "pch.h"
#include "ActorStopMessage.h"

int ActorStopMessage::execute(tdaf::Actor* actor)
{
    actor->setStopFlag();
    return 0;
}
