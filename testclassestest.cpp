#include <iostream>
#include "testclasses.h"

template <class Action>
void Run2(Action action)
{
    action();
}

template <class Action>
void Run(Action action)
{
    Run2(action);
}

int main(int argc, char* argv[])
{

    Run([a = A{ 33 }]() { std::cout << a.value << std::endl; });


    return 0;
}