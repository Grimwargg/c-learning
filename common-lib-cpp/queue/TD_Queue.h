#pragma once
#include <condition_variable>
#include <mutex>
#include <queue>

namespace tdqueue
{
	template <typename T>
	class TD_Queue
	{
		std::deque<T> m_queue;
		std::mutex m_mutex;
		std::condition_variable m_cv;
		void push(T item)
		{
			std::lock_guard<std::mutex> lock(m_mutex);
			m_queue.push_back(item);
			m_cv.notify_one();
		}

	public:
		void enqueue(T&& item, bool highPrio = false)
		{
			//std::unique_lock<std::mutex> lock(m_mutex);
			std::lock_guard<std::mutex> lock(m_mutex);
			//m_queue.push(std::move(item));
			if (highPrio) m_queue.emplace_front(item);
			else m_queue.emplace_back(item);
			m_cv.notify_one();
		}

		void enqueue(T& item, bool highPrio = false)
		{
			std::lock_guard<std::mutex> lock(m_mutex);
			if (highPrio)m_queue.push_front(item);
			else m_queue.push_back(item);
			m_cv.notify_one();
		}


		T dequeue()
		{
			std::unique_lock<std::mutex> lock(m_mutex);
			//std::lock_guard<std::mutex> lock(m_mutex); 
			while (m_queue.empty())
			{
				m_cv.wait(lock);
			}
			T val = m_queue.front();
			m_queue.pop_front();
			return val;

		}

		size_t queueSize()
		{
			return m_queue.size();
		}

		T previewItem()
		{
			return m_queue.front();
		}


	};
}

