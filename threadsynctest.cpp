#include <iostream>
#include <thread>
#include <atomic>
#include <string>
#include <list>
#include <chrono>

class AbstractWorker
{
	std::atomic<int> m1;
	std::atomic<int> m2;
	std::thread thread;
	std::atomic<bool> stopFlag;
	virtual void Proc() = 0;
public:
	void Stop() { stopFlag = true; }

	void Join() { thread.join(); }

	void Run()
	{
		++m2;
		--m1;
	}

	void Wait() { while (m2) std::this_thread::yield(); }

	AbstractWorker() :
		stopFlag(false),
		m1(0),
		m2(0),
		thread
		{
			[this]()
			{
				while (1)
				{
					++m1;
					while (m1 && !stopFlag)
							std::this_thread::yield();
					if (stopFlag)
					{
						--m2;
						break;
					}
					Proc();
					--m2;
				}
			}
		}
	{ }

	AbstractWorker(const AbstractWorker&) = delete;
	AbstractWorker(AbstractWorker&&) = delete;
};

class SomeWorker : public AbstractWorker
{
	std::string value;
	void Proc() override
	{
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
		std::cout << "\t" << value << std::endl;
	}
public:
	SomeWorker(std::string value) : value(std::move(value))
	{ }
};

int main(int argc, char* argv[])
{
	std::list<SomeWorker> workers;
	workers.emplace_back("odin");
	workers.emplace_back("dva");
	workers.emplace_back("tri");



	for (int n = 0; n < 5; ++n)
	{
		std::cout << "run" << std::endl;
		for (auto i = workers.begin(); i != workers.end(); ++i)
			i->Run();
		std::cout << "wait" << std::endl;
		for (auto i = workers.begin(); i != workers.end(); ++i)
			i->Wait();
	}

	std::cout << "stop" << std::endl;
	for (auto i = workers.begin(); i != workers.end(); ++i)
		i->Stop();
	for (auto i = workers.begin(); i != workers.end(); ++i)
		i->Join();

	std::cout << "done" << std::endl;

	return 0;
}