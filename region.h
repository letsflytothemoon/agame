#ifndef __region_h__
#define __region_h__
#include "geometry.h"
#include "ringlist.h"
#include "sets.h"
#include "utilz.h"

namespace regions
{
    using namespace geometry;

    class SimpleRegionStrat
    {
        Rect rect;
    public:
        int color;

        void Add(const Point2& point, int count)
        {
            if(!count)
                rect = { point.x, point.x, point.y, point.y };
            else
                rect.Add(point);
        }

        Rect GetRect() const { return rect; }
    };

    typedef RingList<Point2, SimpleRegionStrat> SimpleRegion;

    class ComplexRegionStrat
    {
        Rect rect;
    public:
        void Add(const SimpleRegion& region, int count)
        {
            if (!count)
                rect = region.GetRect();
            else
                region.ForEach([this](const Point2& point) { rect.Add(point); });
        }

        Rect GetRect() const { return rect; }
    };

    typedef RingList<SimpleRegion, ComplexRegionStrat> ComplexRegion;
}

#endif
