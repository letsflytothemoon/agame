#ifndef __rendercalcs_h__
#define __rendercalcs_h__
#include "region.h"

namespace render
{
    using namespace regions;

    struct ExtendedFace
    {
        geometry::Plane     plane;
        geometry::Position3 position;
        geometry::Position3 reversed;
        int                 color;
        ComplexRegion       regions;
        SimpleRegion        clipped;
    };

    template <class Left, class Right>
    void Cut(typename regions::SimpleRegion::Enumerator src, const geometry::Straight2& cutLine, Left left, Right right)
    {
        int side = 0;
        for (int i = 0; side == 0; src.Next())
        {
            if (++i >= src.Count()) throw "broken poly";
            double d = (src.Current() - cutLine.o).CounterClock() * cutLine.v;
            if (d != 0)
            {
                side = d > 0 ? 1 : -1;
                break;
            }
        }

        geometry::Point2 prevPoint = src.Current();
        src.Next();
        int prevSide = side;
        int prevSideNoZero = side;
        int sideNoZero = side;

        for (int i = 0; i < src.Count(); i++)
        {
            double d = (src.Current() - cutLine.o).CounterClock() * cutLine.v;
            if (d != 0)
            {
                side = d > 0 ? 1 : -1;
                sideNoZero = side;
            }
            else side = 0;

            if (sideNoZero != prevSideNoZero)
            {
                if (prevSide == 0)
                {
                    if (sideNoZero > 0) right(prevPoint);
                    else left(prevPoint);
                }
                else
                {
                    const geometry::Vector2 v = src.Current() - prevPoint;
                    const geometry::Vector2 x = src.Current() - cutLine.o;

                    geometry::LinearEquation2 lq{ v.x, v.y, cutLine.v.x, cutLine.v.y };

                    geometry::Point2 crestPoint = cutLine.o + cutLine.v * lq.B(x.x, x.y);

                    if (d == 0) throw "something goes wrong";

                    left(crestPoint);
                    right(crestPoint);
                }
            }

            prevPoint = src.Current();
            if (sideNoZero > 0) right(prevPoint);
            else left(prevPoint);
            prevSide = side;
            if (side != 0)
                prevSideNoZero = side;
            src.Next();
        }
    }

    struct NoAction { template <class ... Args> inline void operator()(Args&& ...) const { } };

    bool Clip(geometry::Vector3 normal, ExtendedFace& face)
    {
        geometry::Straight3 cutLine = face.reversed.Put(geometry::Straight3{ {0, 0, 0}, face.position.basis.k.Mul(normal) });

        regions::ComplexRegion resultComplexRegion;

        face.regions.ForEach(
            [&cutLine, &resultComplexRegion]
            (regions::SimpleRegion& region)
            {
                regions::SimpleRegion resultSimpleRegion;
                Cut(
                    region,
                    geometry::Straight2{ {cutLine.o.x, cutLine.o.y}, {cutLine.v.x, cutLine.v.y} },
                    NoAction{},
                    [&resultSimpleRegion](const geometry::Point2& p)
                    {
                        resultSimpleRegion.Add(p);
                    });

                if (resultSimpleRegion.Count())
                    resultComplexRegion.Add(std::move(resultSimpleRegion));
            }
        );

        face.regions = std::move(resultComplexRegion);

        return face.regions.Count();
    }

    void Clip(geometry::Point3 point, geometry::Vector3 normal, ExtendedFace& face)
    {
        geometry::Vector3 cutLineDirection = face.position.basis.k.Mul(normal);

        if (cutLineDirection == geometry::Vector3{ 0, 0, 0 })
            return;

        geometry::Straight2 cutLine;

        With(
            geometry::Position3{
                    face.position.o,
                    {
                        face.position.basis.i,
                        face.position.basis.j,
                        cutLineDirection.Mul(normal)
                    } }.Reverse().Put(point),
            [&cutLine](const geometry::Point3& p) { cutLine.o = { p.x, p.y }; });

        With(
            face.reversed.Put(cutLineDirection),
            [&cutLine](const geometry::Vector3& v) { cutLine.v = { v.x, v.y }; });

        regions::ComplexRegion resultComplexRegion;

        face.regions.ForEach([&cutLine, &resultComplexRegion](regions::SimpleRegion& region)
            {
                regions::SimpleRegion clipped;
                Cut(region, cutLine, NoAction(), [&clipped](const Point2& point) {clipped.Add(point); });
                clipped.color = region.color;
                if (clipped.Count())
                    resultComplexRegion.Add(std::move(clipped));
            }
        );

        face.regions = std::move(resultComplexRegion);
    }
}

#endif