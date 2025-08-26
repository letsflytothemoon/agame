#include <iostream>
#include <cmath>
#include "geometry.h"
#include "model.h"
#include "linqadapters.h"
using namespace regions;

using namespace geometry;
using namespace linqxd;






int main(int argc, char* argv[])
{
    Plane plane
    {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1}
    };

    Position3 position
    {
        plane.a,
        {
            plane.b - plane.a,
            plane.c - plane.a,
            (plane.b - plane.a).Mul(plane.c - plane.a)
        }
    };

    ExtendedFace face
    {
        plane,
        position,
        position.Reverse(),
        100,
        {{{0, 0}, {1, 0}, {0, 1}}}
    };

    Clip({ 0, 0, 0.5 }, { 0, 0, -1 }, face);

    Linq(face.regions).ForEach([](auto region)
        {
            region.ForEach([](auto p)
                {
                    std::cout << "{ " << p.x << ", " << p.y << " }" << std::endl;
                });
        });

    return 0;
}