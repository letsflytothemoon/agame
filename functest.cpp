#include <functional>
#include "testclasses.h"


void F(A&& a)
{
	[&a]() {}();
}


int main(int argc, char* argv[])
{
	F(A{});
	return 0;
}