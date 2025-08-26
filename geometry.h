#ifndef __geometry_h__
#define __geometry_h__

namespace geometry
{
    class LinearEquation2
    {
        double x1, x2, y1, y2;
        double d;
    public:
        LinearEquation2(double x1, double y1, double x2, double y2) : x1{ x1 }, y1{ y1 }, x2{ x2 }, y2{ y2 }, d{ x1 * y2 - y1 * x2 } { }
        bool HasRoot() const { return d != 0; }
        double A(double c1, double c2) const { return (c1 * y2 - c2 * y1) / d; }
        double B(double c1, double c2) const { return (x1 * c2 - y1 * c1) / d; }
    };

    struct Vector2
    {
        double x, y;
        Vector2 operator+(const Vector2& other) const { return { x + other.x, y + other.y }; }
        Vector2 operator-(const Vector2& other) const { return { x - other.x, y - other.y }; }
        double operator*(const Vector2& other) const { return x * other.x + y * other.y; }
        Vector2 operator*(double r) const { return { x * r, y * r }; }
        Vector2 Clockwise() const { return { y, -x }; }
        Vector2 CounterClock() const { return { -y, x }; }
    };

    struct Point2
    {
        double x, y;
        Point2 operator+(const Vector2& vector) const { return { x + vector.x, y + vector.y }; }
        Point2 operator-(const Vector2& vector) const { return { x - vector.x, y - vector.y }; }
        Vector2 operator-(const Point2& other) const { return { x - other.x, y - other.y }; }
    };

    struct Straight2
    {
        Point2 o;
        Vector2 v;
    };

    struct Rect
    {
        double left, right, bot, top;
        void Add(const Point2& point)
        {
            left  = std::min(left,  point.x);
            right = std::max(right, point.x);
            bot   = std::min(bot,   point.y);
            top   = std::max(top,   point.y);
        }

        bool IsIntersect(const Rect& other)
        {
            return other.right > left && other.left < right && other.bot < top && other.top > bot;
        }
    };

    struct Vector3
    {
        double x, y, z;
        Vector3 operator+(const Vector3& other) const { return { x + other.x, y + other.y, z + other.z }; }
        Vector3 operator-(const Vector3& other) const { return { x - other.x, y - other.y, z - other.z }; }
        double operator*(const Vector3& other) const { return x * other.x + y * other.y + z * other.z; }
        Vector3 operator*(double r) const { return { x * r, y * r, z * r }; }
        Vector3 operator-() const { return { -x, -y, -z }; }
        Vector3 Mul(const Vector3& other) const
        {
            return
            {
                y * other.z - other.y * z,
                other.x * z - x * other.z,
                x * other.y - other.x * y
            };
        }
        bool operator ==(const Vector3& other) const { return x == other.x && y == other.y && z == other.z; }
    };

    struct Point3
    {
        double x, y, z;
        Point3 operator+(const Vector3& vector) const { return { x + vector.x, y + vector.y, z + vector.z }; }
        Point3 operator-(const Vector3& vector) const { return { x - vector.x, y - vector.y, z - vector.z }; }
        Vector3 operator-(const Point3& other) const { return { x - other.x, y - other.y, z - other.z }; }
        Point3 operator-() const { return { -x, -y, -z }; }
    };

    struct Plane
    {
        Point3 a, b, c;
        Vector3 Norm() const
        { return (b - a).Mul(c - a); }
    };

    struct Straight3
    {
        Point3 o;
        Vector3 v;
    };

    struct Basis3
    {
        Vector3 i, j, k;
        Point3 Put(const Point3& point) const
        { return Point3{0, 0, 0} + i * point.x + j * point.y + k * point.z; }
        Vector3 Put(const Vector3& vector) const
        { return i * vector.x + j * vector.y + k * vector.z; }
        Basis3 Put(const Basis3& basis) const
        { return { Put(basis.i), Put(basis.j), Put(basis.k) }; }
        Plane Put(const Plane& plane) const
        { return { Put(plane.a), Put(plane.b), Put(plane.c) }; }
        Straight3 Put(const Straight3& straight) const
        { return { Put(straight.o), Put(straight.v) }; }
        Basis3 Reverse() const
        {
            double d = i.x * (j.y * k.z - k.y * j.z) - i.y * (j.x * k.z - k.x * j.z) + i.z * (j.x * k.y - k.x * j.y);
            return
            {
                {
                    (j.y * k.z - j.z * k.y) / d,
                    -(i.y * k.z - i.z * k.y) / d,
                    (i.y * j.z - i.z * j.y) / d
                },
                {
                    -(j.x * k.z - j.z * k.x) / d,
                    (i.x * k.z - i.z * k.x) / d,
                    -(i.x * j.z - i.z * j.x) / d
                },
                {
                    (j.x * k.y - j.y * k.x) / d,
                    -(i.x * k.y - i.y * k.x) / d,
                    (i.x * j.y - i.y * j.x) / d
                }
            };
        }
    };

    struct Position3
    {
        Point3 o;
        Basis3 basis;
        Point3 Put(const Point3& point) const
        {
            return basis.Put(point) + Vector3{ o.x, o.y, o.z };
        }
        Vector3 Put(const Vector3& vector) const
        { return basis.Put(vector); }
        Position3 Put(const Position3& position) const
        { return { Put(position.o), basis.Put(position.basis) }; }
        Plane Put(const Plane& plane) const
        { return { Put(plane.a), Put(plane.b), Put(plane.c) }; }
        Straight3 Put(const Straight3& straight) const
        { return { Put(straight.o), Put(straight.v) }; }
        Position3 Reverse() const
        {
            Basis3 reversed = basis.Reverse();
            return { -reversed.Put(o), reversed };
        }
    };
}

#endif