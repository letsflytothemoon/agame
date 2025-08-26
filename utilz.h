#ifndef __utilz_h__
#define __utilz_h__
#include <functional>

template <class T, class Func>
auto With(T inst, const Func& func)
{
    return func(inst);
}
#endif