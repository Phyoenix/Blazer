#ifndef ACER_UTIL_MATH_H
#define ACER_UTIL_MATH_H

#include <pbrt/pbrt.h>
#include <pbrt/util/check.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace acer {

template <typename T>
ACER_CPU_GPU inline T Clamp(T val, T low, T high) {
    return std::min(std::max(val, low), high);
}

template <int n>
ACER_CPU_GPU inline Float Pow(Float v) {
    if (n == 0)
        return 1;
    Float n2 = Pow<n / 2>(v);
    return n2 * n2 * Pow<n & 1>(v);
}

template <>
ACER_CPU_GPU inline Float Pow<1>(Float v) {
    return v;
}

template <>
ACER_CPU_GPU inline Float Pow<0>(Float) {
    return 1;
}

ACER_CPU_GPU inline Float Radians(Float deg) { return deg * Pi / 180.0f; }
ACER_CPU_GPU inline Float Degrees(Float rad) { return rad * 180.0f / Pi; }

ACER_CPU_GPU inline Float Lerp(Float t, Float a, Float b) { return (1 - t) * a + t * b; }

ACER_CPU_GPU inline bool IsNaN(Float v) { return std::isnan(v); }
ACER_CPU_GPU inline bool IsInf(Float v) { return std::isinf(v); }

template <typename T>
class Vector2 {
  public:
    T x = 0, y = 0;
    Vector2() = default;
    Vector2(T x, T y) : x(x), y(y) {}
    T operator[](int i) const { return (&x)[i]; }
    T &operator[](int i) { return (&x)[i]; }
};

template <typename T>
class Vector3 {
  public:
    T x = 0, y = 0, z = 0;
    Vector3() = default;
    Vector3(T x, T y, T z) : x(x), y(y), z(z) {}

    T operator[](int i) const { return (&x)[i]; }
    T &operator[](int i) { return (&x)[i]; }

    Vector3 operator+(const Vector3 &v) const { return {x + v.x, y + v.y, z + v.z}; }
    Vector3 operator-(const Vector3 &v) const { return {x - v.x, y - v.y, z - v.z}; }
    Vector3 operator*(T s) const { return {x * s, y * s, z * s}; }
    Vector3 operator/(T s) const { return {x / s, y / s, z / s}; }
    Vector3 &operator+=(const Vector3 &v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    Vector3 &operator-=(const Vector3 &v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    Vector3 &operator*=(T s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    friend Vector3 operator*(T s, const Vector3 &v) { return v * s; }
};

using Vector2f = Vector2<Float>;
using Vector3f = Vector3<Float>;
using Point2f = Vector2f;
using Point3f = Vector3f;
using Normal3f = Vector3f;

ACER_CPU_GPU inline Float Dot(const Vector3f &a, const Vector3f &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

ACER_CPU_GPU inline Vector3f Cross(const Vector3f &a, const Vector3f &b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

ACER_CPU_GPU inline Float LengthSquared(const Vector3f &v) { return Dot(v, v); }
ACER_CPU_GPU inline Float Length(const Vector3f &v) { return std::sqrt(LengthSquared(v)); }

ACER_CPU_GPU inline Vector3f Normalize(const Vector3f &v) {
    Float len = Length(v);
    if (len == 0)
        return v;
    return v / len;
}

ACER_CPU_GPU inline Vector3f FaceForward(const Vector3f &target, const Vector3f &n) {
    return Dot(target, n) < 0 ? -target : target;
}

class Bounds2f {
  public:
    Point2f pMin, pMax;
    Bounds2f() = default;
    Bounds2f(const Point2f &p) : pMin(p), pMax(p) {}
    Bounds2f(const Point2f &p1, const Point2f &p2)
        : pMin({std::min(p1.x, p2.x), std::min(p1.y, p2.y)}),
          pMax({std::max(p1.x, p2.x), std::max(p1.y, p2.y)}) {}

    Vector2f Diagonal() const { return pMax - pMin; }
    Float Area() const {
        Vector2f d = Diagonal();
        return d.x * d.y;
    }
};

class Bounds3f {
  public:
    Point3f pMin, pMax;
    Bounds3f() = default;
    Bounds3f(const Point3f &p) : pMin(p), pMax(p) {}
    Bounds3f(const Point3f &p1, const Point3f &p2)
        : pMin({std::min(p1.x, p2.x), std::min(p1.y, p2.y), std::min(p1.z, p2.z)}),
          pMax({std::max(p1.x, p2.x), std::max(p1.y, p2.y), std::max(p1.z, p2.z)}) {}

    Bounds3f Union(const Bounds3f &b) const {
        return Bounds3f(
            {std::min(pMin.x, b.pMin.x), std::min(pMin.y, b.pMin.y), std::min(pMin.z, b.pMin.z)},
            {std::max(pMax.x, b.pMax.x), std::max(pMax.y, b.pMax.y), std::max(pMax.z, b.pMax.z)});
    }

    Vector3f Diagonal() const { return pMax - pMin; }
    Float SurfaceArea() const {
        Vector3f d = Diagonal();
        return 2 * (d.x * d.y + d.x * d.z + d.y * d.z);
    }
    int MaximumExtent() const {
        Vector3f d = Diagonal();
        if (d.x > d.y && d.x > d.z)
            return 0;
        if (d.y > d.z)
            return 1;
        return 2;
    }
    Point3f Centroid() const { return (pMin + pMax) * 0.5f; }
};

ACER_CPU_GPU inline Bounds3f Union(const Bounds3f &b, const Point3f &p) {
    return Bounds3f(
        {std::min(b.pMin.x, p.x), std::min(b.pMin.y, p.y), std::min(b.pMin.z, p.z)},
        {std::max(b.pMax.x, p.x), std::max(b.pMax.y, p.y), std::max(b.pMax.z, p.z)});
}

class Ray {
  public:
    Point3f o;
    Vector3f d;
    Float tMax = std::numeric_limits<Float>::infinity();
    Float time = 0;

    Ray() = default;
    Ray(const Point3f &o, const Vector3f &d, Float tMax = std::numeric_limits<Float>::infinity(),
        Float time = 0)
        : o(o), d(d), tMax(tMax), time(time) {}

    Point3f operator()(Float t) const { return o + d * t; }
};

struct RayHit {
    Float t = std::numeric_limits<Float>::infinity();
    bool hit = false;
};

ACER_CPU_GPU inline bool Intersect(const Bounds3f &b, const Ray &ray, Float *tHitMin,
                                 Float *tHitMax) {
    Float t0 = 0, t1 = ray.tMax;
    for (int i = 0; i < 3; ++i) {
        Float invDir = 1 / ray.d[i];
        Float tNear = (b.pMin[i] - ray.o[i]) * invDir;
        Float tFar = (b.pMax[i] - ray.o[i]) * invDir;
        if (tNear > tFar)
            std::swap(tNear, tFar);
        t0 = tNear > t0 ? tNear : t0;
        t1 = tFar < t1 ? tFar : t1;
        if (t0 > t1)
            return false;
    }
    *tHitMin = t0;
    *tHitMax = t1;
    return true;
}

}  // namespace acer

#endif  // ACER_UTIL_MATH_H
