#pragma once
#include "TD_AF_Message.h"
#include "Actor.h"
namespace tdaf
{
	class Actor;
}

class ActorStopMessage : public TD_AF_Message
{
public:
	virtual int execute(tdaf::Actor* actor);
};

