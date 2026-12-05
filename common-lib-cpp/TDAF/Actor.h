#pragma once
#include "ActorMessageQueue.h"
#include "TD_AF_Message.h" 
#include "ActorStopMessage.h"
#include <iostream>
#include <vector>
#include <memory>
#include <thread>

class TD_AF_Message;

namespace tdaf
{
	class Actor
	{
	private:
		ActorMessageQueue* mSelfEnqueuer{};
		//std::shared_ptr<ActorMessageQueue> mSelfEnqueuer{};
		ActorMessageQueue* mCallerEnqueuer{};
		//std::shared_ptr<ActorMessageQueue> mCallerEnqueuer{};
		std::thread mActorThread{};
		std::vector<ActorMessageQueue*> mNestedActorsQueues{};
		TD_AF_Message* mStopMessage;
		bool mLaunched{};
		bool mStopActor{};
		bool mHasCaller{};
		int launchActorEngine();
		ActorMessageQueue& getSelfEnqueuer();
		void writeCallerEnqeueuer(ActorMessageQueue* callerEnqueuer);
		void setNested();
	public:
		Actor(); 
		~Actor();
		int launchActorAsRoot();
		void actorEngine();
		virtual bool handleActorError(int err);
		virtual int preLaunchInit();
		virtual int executeMessage(TD_AF_Message* message);
		virtual void stopCore();
		//int executeMessageFunctor(auto functor);	
		int sendMessage(TD_AF_Message* message);
		void setStopFlag();
		int sendStopMessage(bool highPrio = false);
	protected:
		ActorMessageQueue* launchNestedActor(Actor* nestedActor);
		
	};
	
}



