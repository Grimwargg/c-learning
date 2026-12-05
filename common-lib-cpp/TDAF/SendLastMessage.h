#pragma once
#include "TD_AF_Message.h"
#include "Actor.h"
namespace tdaf
{
	class Actor;
}
class SendLastMessage : public TD_AF_Message
{
public:
	virtual int execute(tdaf::Actor* actor);
};

