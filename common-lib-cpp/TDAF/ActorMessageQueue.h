#pragma once
#include "../queue/TD_Queue.h"
#include "TD_AF_Message.h" 


		class ActorMessageQueue
		{
		private:
			tdqueue::TD_Queue<TD_AF_Message*> m_queue{};
		public:
			void enqueue(TD_AF_Message& message, bool highPrio = false)
			{
				m_queue.enqueue(&message, highPrio);
			}

			void enqueue(TD_AF_Message* message, bool highPrio = false)
			{
				m_queue.enqueue(message, highPrio);
			}

			TD_AF_Message* dequeue()
			{
				//TD_AF_Message* receivedMessagePtr{m_queue.dequeue()};
				//return receivedMessagePtr;
				return m_queue.dequeue();
			}

		};

