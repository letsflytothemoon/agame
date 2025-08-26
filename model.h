#ifndef __model_h__
#define __model_h__
#include <functional>
#include <list>
#include <vector>
#include "geometry.h"
#include "region.h"
#include "sets.h"
#include "utilz.h"

struct ModelFace
{
    geometry::Point3 a, b, c;
    int color;
};

class Cube
{
    std::vector<geometry::Point3> dots;
    struct Face
    {
        int indexes[3];
        int color;
    };
    std::vector<Face> faces;
    std::vector<geometry::Point3> positioned;
    geometry::Position3 position;
    bool actual;
public:
    Cube() :
        dots {
            {-1, -1, -1},
            { 1, -1, -1},
            { 1,  1, -1},
            {-1,  1, -1},
            {-1, -1,  1},
            { 1, -1,  1},
            { 1,  1,  1},
            {-1,  1,  1}
        },
        faces {
            {{0, 2, 1}, 255},
            {{0, 3, 2}, 255},
            {{4, 5, 6}, 255},
            {{4, 6, 7}, 255},
            {{2, 6, 5}, 255},
            {{1, 2, 5}, 255},
            {{0, 1, 5}, 255},
            {{0, 5, 4}, 255},
            {{0, 4, 7}, 255},
            {{0, 7, 3}, 255},
            {{3, 6, 2}, 255},
            {{2, 7, 6}, 255}
        },
        positioned {dots},
        position {
            {0, 0, 0},
            {
                {1, 0, 0},
                {0, 1, 0},
                {0, 0, 1}
            }
        },
        actual{false}
        { }
    
    void SetPosition(const geometry::Position3& newPosition)
    {
        position = newPosition;
        actual = false;
    }

    void ForEach(std::function<void(ModelFace)> action)
    {
        if (!actual)
            for (int i = 0; i < dots.size(); ++i)
                positioned[i] = position.Put(dots[i]);
        actual = true;
        for (auto i = faces.begin(); i != faces.end(); ++i)
            action({ positioned[i->indexes[0]] , positioned[i->indexes[1]], positioned[i->indexes[2]], i->color });
    }

    int Count() const { return faces.size(); }
};


#endif