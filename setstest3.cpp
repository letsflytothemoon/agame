#include <iostream>
#include <vector>
#include "sets.h"
#include "testclasses.h"

using namespace sets;

template <class T>
class SomeC
{
public:
	SomeC(std::initializer_list<T> init) {}
};



int main(int argc, char* argv[])
{
	SomeC<int>{1, 2, 3};
	
	

	return 0;
}