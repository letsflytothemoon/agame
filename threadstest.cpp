#include <iostream>
#include <thread>
#include <atomic>
#include <functional>
#include <vector>
#include <memory>
#include "testclasses.h"

class Thread
{
	std::atomic<bool> m1;
	std::atomic<bool> m2;
	std::thread thread;
	std::atomic<bool> stopFlag;
	std::function<void()> proc;
public:
	template <class T>
	class Result
	{
		Thread& thread;
		std::shared_ptr<T> value_ptr;
	public:
		Result(Thread& thread) : thread(thread), value_ptr{new T} {}

		operator T& () const
		{
			thread.Wait();
			return *value_ptr;
		}

		void Set(T&& value) const
		{
			*value_ptr = std::forward<T>(value);
		}

		T& operator*() const { thread.Wait(); return *value_ptr; }
	};

	void Stop() { stopFlag = true; }

	void Join() { thread.join(); }

	template <class T, class R = decltype(((T*)nullptr)->operator()())>
	Result<R> Run(T func)
	{
		Result<R> result(*this);
		proc = [func = std::move(func), result]() { result.Set(func()); };
		m2 = true;
		m1 = false;
		return result;
	}

	void Run(std::function<void()> func)
	{
		proc = [func = std::move(func)]() { func(); };
		m2 = true;
		m1 = false;
	}

	void Wait() { while (m2) std::this_thread::yield(); }

	bool IsBusy() { return m2; }

	Thread() :
		stopFlag(false),
		m1(true),
		m2(false),
		thread
		{
			[this]()
			{
				while (1)
				{
					while (m1 && !stopFlag)
							std::this_thread::yield();
					if (stopFlag)
					{
						m2 = false;
						break;
					}
					proc();
					m2 = false;
					m1 = true;
				}
			}
		}
	{ }

	Thread(const Thread&) = delete;
	Thread(Thread&&) = delete;
};

int main(int argc, char* argv[]) {
	Thread thread[4];

	std::vector<Thread::Result<const char*>> r;

	r.push_back(thread[0].Run([]() { std::this_thread::sleep_for(std::chrono::seconds(1)); return "odin";}));
	r.push_back(thread[1].Run([]() { std::this_thread::sleep_for(std::chrono::seconds(2)); return "dva";}));
	r.push_back(thread[2].Run([]() { std::this_thread::sleep_for(std::chrono::seconds(3)); return "tri";}));
	r.push_back(thread[3].Run([]() { std::this_thread::sleep_for(std::chrono::seconds(4)); return "chetire";}));
	
	for (auto i = r.begin(); i != r.end(); ++i)
		std::cout << **i << std::endl;

	for (auto i = 0; i < 4; ++i)
		thread[i].Stop();
	for (auto i = 0; i < 4; ++i)
		thread[i].Join();

	return 0;
}