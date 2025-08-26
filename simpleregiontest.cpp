#include <iostream>
#include <list>
#include "testclasses.h"
#include "linqadapters.h"
#include "ringlist.h"

using namespace linqxd;



int main(int argc, char* argv[])
{
	std::list<RingList<A>> list = { {{1}, {2}, {3}}, {{11}, {22}} };

	

	Linq(list).ForEach([](RingList<A>& ring)
		{
			ring.ForEach([](const A& a) { std::cout << a.value << std::endl; });
		});


	return 0;
}