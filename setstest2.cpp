#include <iostream>
#include <vector>
#include "sets.h"
#include "testclasses.h"

using namespace sets;

template <class T>
void F(T&&v)
{
	std::cout << Info<T&&>() << std::endl;
	std::cout << Info<T>() << std::endl;
	std::cout << Info<decltype(v)>() << std::endl;
}

auto f =
	[](auto&& v)
	{
		std::cout << Info<decltype(v)>() << std::endl;
		F(v);
	};

int main(int argc, char* argv[])
{
	A a;
	f(A{});
	f(a);
	f((const A&)a);
	return 0;
}