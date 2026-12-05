#pragma once
//#include "Actor.h"
namespace tdaf
{
	class Actor;
}
//class tdaf::Actor;

	class TD_AF_Message
	{
	public:
		virtual ~TD_AF_Message() {}
		virtual int execute(tdaf::Actor* actor);
	};

	/*class StopActorMessage : public TD_AF_Message
	{
		int execute(tdaf::Actor* actor) override
		{
			actor->setStopFlag();
		}
	};*/

	/*class StopActorMessage : public TD_AF_Message
	{
		int execute(tdaf::Actor* actor) override;
	};*/

