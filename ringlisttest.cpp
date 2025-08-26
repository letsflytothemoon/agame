#include <iostream>
#include "ringlist.h"
#include "linqxd.h"
#include "testclasses.h"

template <class T>
void Print(T inst) { std::cout << inst << std::endl; }

int main(int argc, char* argv[])
{
    RingList<RingList<A>> rings;

    With<RingList<A>*>(new RingList<A>, [&rings](RingList<A>* ptr)
    {
        ptr->Add<A>(1);
        ptr->Add<A>(2);
        ptr->Add<A>(3);
        rings.Add(std::move(*ptr));
        delete ptr;
    });

    With<RingList<A>*>(new RingList<A>, [&rings](RingList<A>* ptr)
    {
        ptr->Add<A>(44);
        ptr->Add<A>(55);
        ptr->Add<A>(66);
        rings.Add(std::move(*ptr));
        delete ptr;
    });

    With<RingList<A>*>(new RingList<A>, [&rings](RingList<A>* ptr)
    {
        ptr->Add<A>(1022);
        ptr->Add<A>(1023);
        ptr->Add<A>(1025);
        rings.Add(*ptr);
        delete ptr;
    });

    std::cout << "//print all" << std::endl;
    rings.ForEach([](const RingList<A>& ring){ ring.ForEach([](int i){ std::cout << i << std::endl; }); });
    std::cout << "//modify all" << std::endl;
    int counter = 0;
    rings.ForEach([&counter](RingList<A>& ring){ ring.ForEach([&counter](A& a){ a.value = counter++; }); });
    std::cout << "//print modified" << std::endl;
    rings.ForEach([](const RingList<A>& ring){ ring.ForEach([](const A& a){ std::cout << a.value << std::endl; }); });

    std::cout << "//create another one" << std::endl;
    RingList<A> some;
    some.Add(A(11));
    some.Add(A(12));
    some.Add(A(13));

    std::cout << "//copy ring" << std::endl;
    RingList<A> copy {some};
    std::cout << "//move ring" << std::endl;
    RingList<A> moved {std::move(some)};
    std::cout << "//done" << std::endl;
    return 0;
}