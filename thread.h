#ifndef __thread_h__
#define __thread_h__
#include <atomic>
#include <thread>
#include <functional>
#include <memory>
#include <chrono>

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
		Result(Thread& thread) : thread{ thread }, value_ptr{ std::make_shared<T>() } { }

		operator T& () const
		{
			thread.Wait();
			return *value_ptr;
		}

		void Set(const T& value) const
		{
			*value_ptr = value;
		}

		void Set(T&& value) const
		{
			*value_ptr = std::move(value);
		}
		T& operator*() const { thread.Wait(); return *value_ptr; }
	};

	void Stop() { stopFlag = true; }

	void Join() { thread.join(); }

	template <class T, class U>
	struct NotSame { typedef T ResultT; };

	template <class T>
	struct NotSame<T, T> {};

	template <class Func, class R = std::result_of_t<Func()>, class Ns = typename NotSame<R, void>::ResultT>
	Result<R> Run(const Func& func)
	{
		Result<R> result(*this);
		proc =
			[&func, result]() {
				result.Set(std::forward<R>(func()));
			};
		m2 = true;
		m1 = false;
		return result;
	}

	template <class Func, class R = std::result_of_t<Func()>, class Ns = typename NotSame<R, void>::ResultT>
	Result<R> Run(Func&& func)
	{
		Result<R> result(*this);
		proc =
			[func, result]() {
				result.Set(std::forward<R>(func()));
			};
		m2 = true;
		m1 = false;
		return result;
	}

	void Run(const std::function<void()>& func)
	{
		proc = [&func]() { func(); };
		m2 = true;
		m1 = false;
	}

	void Run(std::function<void()>&& func)
	{
		proc = [func]() { func(); };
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
	Thread(Thread&&) = default;
};
#endif