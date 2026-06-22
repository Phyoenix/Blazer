#ifndef ACER_BASE_INTERACTION_H
#define ACER_BASE_INTERACTION_H

#include <pbrt/util/math.h>
#include <pbrt/util/spectrum.h>
#include <pbrt/util/transform.h>

namespace acer {

struct SurfaceInteraction {
    Point3f p;
    Float time = 0;
    Normal3f n;
    Normal3f shadingN;
    Vector2f uv;
    Vector3f dpdu, dpdv;
    const class Material *material = nullptr;
    const class Shape *shape = nullptr;

    Vector3f ToLocal(const Vector3f &v) const {
        Vector3f s = Normalize(dpdu);
        Vector3f t = Normalize(Cross(shadingN, s));
        s = Cross(t, shadingN);
        return {Dot(v, s), Dot(v, t), Dot(v, shadingN)};
    }

    Vector3f ToWorld(const Vector3f &v) const {
        Vector3f s = Normalize(dpdu);
        Vector3f t = Normalize(Cross(shadingN, s));
        s = Cross(t, shadingN);
        return v.x * s + v.y * t + v.z * shadingN;
    }
};

}  // namespace acer

#endif  // ACER_BASE_INTERACTION_H
