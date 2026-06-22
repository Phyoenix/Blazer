#ifndef ACER_UTIL_TRANSFORM_H
#define ACER_UTIL_TRANSFORM_H

#include <pbrt/util/math.h>

#include <array>

namespace acer {

class Transform {
  public:
    Transform() { m = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}}; }

    explicit Transform(const std::array<std::array<Float, 4>, 4> &m) : m(m) {}

    static Transform Translate(const Vector3f &delta) {
        Transform t;
        t.m[0][3] = delta.x;
        t.m[1][3] = delta.y;
        t.m[2][3] = delta.z;
        return t;
    }

    static Transform Scale(Float x, Float y, Float z) {
        Transform t;
        t.m[0][0] = x;
        t.m[1][1] = y;
        t.m[2][2] = z;
        return t;
    }

    static Transform RotateY(Float angle) {
        Transform t;
        Float c = std::cos(Radians(angle));
        Float s = std::sin(Radians(angle));
        t.m[0][0] = c;
        t.m[0][2] = s;
        t.m[2][0] = -s;
        t.m[2][2] = c;
        return t;
    }

    static Transform LookAt(const Point3f &pos, const Point3f &look, const Vector3f &up) {
        Vector3f f = Normalize(look - pos);
        Vector3f s = Normalize(Cross(f, up));
        Vector3f u = Cross(s, f);
        Transform t;
        t.m[0][0] = s.x;
        t.m[0][1] = s.y;
        t.m[0][2] = s.z;
        t.m[1][0] = u.x;
        t.m[1][1] = u.y;
        t.m[1][2] = u.z;
        t.m[2][0] = -f.x;
        t.m[2][1] = -f.y;
        t.m[2][2] = -f.z;
        t.m[0][3] = -Dot(s, pos);
        t.m[1][3] = -Dot(u, pos);
        t.m[2][3] = Dot(f, pos);
        return t;
    }

    Transform operator*(const Transform &t2) const {
        Transform result;
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                result.m[i][j] = m[i][0] * t2.m[0][j] + m[i][1] * t2.m[1][j] + m[i][2] * t2.m[2][j] +
                                 m[i][3] * t2.m[3][j];
        return result;
    }

    Point3f operator()(const Point3f &p) const {
        Float x = m[0][0] * p.x + m[0][1] * p.y + m[0][2] * p.z + m[0][3];
        Float y = m[1][0] * p.x + m[1][1] * p.y + m[1][2] * p.z + m[1][3];
        Float z = m[2][0] * p.x + m[2][1] * p.y + m[2][2] * p.z + m[2][3];
        Float w = m[3][0] * p.x + m[3][1] * p.y + m[3][2] * p.z + m[3][3];
        if (w != 1 && w != 0) {
            return {x / w, y / w, z / w};
        }
        return {x, y, z};
    }

    Vector3f operator()(const Vector3f &v) const {
        return {m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
                m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
                m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z};
    }

    Ray operator()(const Ray &r) const {
        Point3f o = (*this)(r.o);
        Vector3f d = (*this)(r.d);
        return Ray(o, d, r.tMax, r.time);
    }

    Transform Inverse() const {
        std::array<std::array<Float, 4>, 4> inv{};
        Float det;
        auto &a = m;
        inv[0][0] = a[1][1] * a[2][2] * a[3][3] - a[1][1] * a[2][3] * a[3][2] - a[2][1] * a[1][2] * a[3][3] +
                  a[2][1] * a[1][3] * a[3][2] + a[3][1] * a[1][2] * a[2][3] - a[3][1] * a[1][3] * a[2][2];
        det = a[0][0] * inv[0][0] + a[0][1] * inv[1][0] + a[0][2] * inv[2][0] + a[0][3] * inv[3][0];
        if (std::abs(det) < 1e-8f)
            return Transform();
        Float invDet = 1 / det;
        for (auto &row : inv)
            for (auto &v : row)
                v *= invDet;
        return Transform(inv);
    }

  private:
    std::array<std::array<Float, 4>, 4> m;
};

}  // namespace acer

#endif  // ACER_UTIL_TRANSFORM_H
