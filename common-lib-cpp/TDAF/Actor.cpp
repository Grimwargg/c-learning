#include "pch.h"
#include "Actor.h"
#include "TD_AF_Message.h"
//#include "ActorStopMessage.h"
#include <typeinfo>


namespace tdaf
{
	//private
	int Actor::launchActorEngine()
	{
		int err = preLaunchInit();
		if (err) return err;
		mActorThread = std::thread(&Actor::actorEngine, this);
		mActorThread.detach();
		return 0;
	}

	//private
	ActorMessageQueue& Actor::getSelfEnqueuer()
	{
		return *mSelfEnqueuer;
	}

	void Actor::writeCallerEnqeueuer(ActorMessageQueue* callerEnqueuer)
	{
		mCallerEnqueuer = callerEnqueuer;
	}
	//private
	void Actor::setNested()
	{
		mHasCaller = true;
	}

	int Actor::launchActorAsRoot()
	{
		if (!mLaunched)
		{//launch actor only if it is not already launched
#ifndef NDEBUG
			std::cout << "Launcing actor from thread: " << std::this_thread::get_id() << '\n';
#endif // !NDEBUG
			return this->launchActorEngine();
			mLaunched = true;
		}

		else return 16;
		
	}

	void Actor::actorEngine()
	{
		//std::cout << "Actor launched. Using thread: " << std::this_thread::get_id() << '\n';
		while (1)//this is the actor's loop
		{
			TD_AF_Message* AF_Message = (*mSelfEnqueuer).dequeue();
#ifndef NDEBUG //this section is compiled only in debug builds!
			const std::type_info& typeInfo = typeid(*AF_Message);
			std::cout << "Actor received message type: " << typeInfo.name() << '\n';
#endif // !NDEBUG
			//int err{ AF_Message->execute(this) };
			int err{ this->executeMessage(AF_Message)};
			delete AF_Message;
			bool stopActor = handleActorError(err);
			if (stopActor || mStopActor) break;
		}
		stopCore();
	}

	bool Actor::handleActorError(int err)
	{
		return (err) ? true : false;

	}

	int Actor::preLaunchInit()
	{
		return 0;
	}

	int Actor::executeMessage(TD_AF_Message* message)
	{
		return message->execute(this);
	}

	void Actor::stopCore()
	{
#ifndef NDEBUG
		std::cout << "stopCore() executed\n";
#endif // !NDEBUG
		for (auto x : mNestedActorsQueues)
		{
			x->enqueue(mStopMessage);
		}
	}

	int Actor::sendMessage(TD_AF_Message* message)
	{
		(*mSelfEnqueuer).enqueue(message);
		return 0;
	}

	void Actor::setStopFlag()
	{
		mStopActor = true;
	}

	int Actor::sendStopMessage(bool highPrio)
	{
		/*static ActorStopMessage stopMessage{};
		ActorStopMessage* stopMessagePtr{ &stopMessage};*/
		//TD_AF_Message* stopMessagePtr{ dynamic_cast<TD_AF_Message*>(new ActorStopMessage) };
		//ActorStopMessage* stopMessagePtr{ new ActorStopMessage}; 
		sendMessage(mStopMessage);
		return 0;
	}

	ActorMessageQueue* Actor::launchNestedActor(Actor* nestedActor)
	{
		nestedActor->writeCallerEnqeueuer(mSelfEnqueuer);
		nestedActor->setNested();
		mNestedActorsQueues.push_back(nestedActor->mSelfEnqueuer);
		nestedActor->launchActorEngine();
		return nestedActor->mSelfEnqueuer;
	}

	Actor::Actor()
	{
		mSelfEnqueuer =  new ActorMessageQueue;
		mStopMessage = new ActorStopMessage;
	}

	Actor::~Actor()
	{
		if (mLaunched) sendStopMessage();
#ifndef NDEBUG
		std::cout << "Actor destroyed!\n";
#endif
		delete mSelfEnqueuer;
		delete mStopMessage;
		if (mHasCaller) delete mCallerEnqueuer;
	}

}
