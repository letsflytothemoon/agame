#include <iostream>
#include <list>
#include "linqxd.h"
#include "linqadapters.h"
#include "testclasses.h"

using namespace linqxd;

int main(int argc, char* argv[])
{
    std::vector<int> nums{ 1, 2, 3, 4, 5 };
    
    Linq(nums).ForEach([](int& i) { i *= 2; });

    Linq(nums).ForEach([](int i) { std::cout << i << std::endl; });

    Linq(std::list<char>{ 'a', 'b', 'c' }).ForEach([](char c) { std::cout << c << std::endl;  });

    Linq({ A{11}, A{22}, A{33} }).ForEach([](const A& a) { std::cout << a.value << std::endl; });

    return 0;
}
