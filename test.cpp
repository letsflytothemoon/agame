#include <iostream>
#include "a.h"
#include "ringlist.h"

int main(int arc, char* argv[])
{
    RingList<int> ring;

    ring.Add(11);
    ring.Add(22);
    ring.Add(33);

    RingList<int> ring2{ring};

    RingListEnumerator<int> enumerator = ring2;
    enumerator.Next();
    enumerator.ForEach([](const int& i){ std::cout << i << std::endl; });

    return 0;
}