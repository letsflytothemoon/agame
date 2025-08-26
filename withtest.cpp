#include <iostream>
#include "testclasses.h"
#include "utilz.h"

int main(int argc, char* argvp[])
{
	With(
		1,
		[]
		(auto i)
		{
			std::cout << (i += 1) << std::endl;
		}
	);



	return 0;
}