#include <iostream>
#include "geometry.h"

using namespace geometry;

std::ostream& operator <<(std::ostream& stream, const Vector3& v)
{
    stream << "{ " << v.x << ", " << v.y << ", " << v.z << " }";
    return stream;
}

int main(int argc, char*argv[])
{
    Basis3 somebasis
    {
        {   3,   5, -7},
        {  11,  13, 17},
        { -19,  23, 29}
    };

    Vector3 someVector {3, 5, 7};

    Position3 position
    {
        {-10, -7, -5},
        //{ 1, 1, 1},
        somebasis
    };

    std::cout << someVector << std::endl;
    std::cout << position.Put(someVector) << std::endl;
    std::cout << position.Reverse().Put(position.Put(someVector)) << std::endl;

    return 0;
}