#include <iostream>
#include "testclasses.h"

template <class T>
void G(T func)
{
    func();
}


int main(int argc, char* argv[])
{
    G([a{ A(22) }](){ std::cout << a.value << std::endl; });

    return 0;
}