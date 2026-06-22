#ifndef ACER_UTIL_SAMPLING_H
#define ACER_UTIL_SAMPLING_H

#include <pbrt/util/math.h>
#include <pbrt/util/rng.h>

namespace acer {

ACER_CPU_GPU inline Float SampleUniform01(Float u) { return u; }

ACER_CPU_GPU inline Float PdfUniform01(Float) { return 1; }

ACER_CPU_GPU inline Vector2f SampleUniformDiskConcentric(const Point2f &u) {
    Float r, theta;
    if (u.x == 0 && u.y == 0)
        return {0, 0};
    if (u.x > u.y) {
        r = u.x;
        theta = (u.y / u.x) * Pi * 0.25f;
    } else {
        r = u.y;
        theta = Pi * 0.5f - (u.x / u.y) * Pi * 0.25f;
    }
    return {r * std::cos(theta), r * std::sin(theta)};
}

ACER_CPU_GPU inline Vector3f SampleUniformSphere(const Point2f &u) {
    Float z = 1 - 2 * u.x;
    Float r = std::sqrt(std::max(0.0f, 1 - z * z));
    Float phi = 2 * Pi * u.y;
    return {r * std::cos(phi), r * std::sin(phi), z};
}

ACER_CPU_GPU inline Float PdfUniformSphere(Float) { return Inv4Pi; }

ACER_CPU_GPU inline Vector3f SampleUniformHemisphere(const Point2f &u) {
    Float z = u.x;
    Float r = std::sqrt(std::max(0.0f, 1 - z * z));
    Float phi = 2 * Pi * u.y;
    return {r * std::cos(phi), r * std::sin(phi), z};
}

ACER_CPU_GPU inline Float PdfUniformHemisphere(Float) { return Inv2Pi; }

ACER_CPU_GPU inline Vector3f SampleCosineHemisphere(const Point2f &u) {
    Point2f d = SampleUniformDiskConcentric(u);
    Float z = std::sqrt(std::max(0.0f, 1 - d.x * d.x - d.y * d.y));
    return {d.x, d.y, z};
}

ACER_CPU_GPU inline Float PdfCosineHemisphere(const Vector3f &w) {
    return w.z > 0 ? w.z * InvPi : 0;
}

ACER_CPU_GPU inline Vector3f SampleUniformCone(const Point2f &u, Float cosThetaMax) {
    Float cosTheta = (1 - u.x) + u.x * cosThetaMax;
    Float sinTheta = std::sqrt(std::max(0.0f, 1 - cosTheta * cosTheta));
    Float phi = u.y * 2 * Pi;
    return {std::cos(phi) * sinTheta, std::sin(phi) * sinTheta, cosTheta};
}

inline Vector3f UniformSampleSphere(RNG &rng) {
    return SampleUniformSphere({rng.UniformFloat(), rng.UniformFloat()});
}

inline Float EstimatePi(int samples, RNG &rng) {
    int inside = 0;
    for (int i = 0; i < samples; ++i) {
        Float x = rng.UniformFloat() * 2 - 1;
        Float y = rng.UniformFloat() * 2 - 1;
        if (x * x + y * y <= 1)
            ++inside;
    }
    return 4.0f * inside / samples;
}

}  // namespace acer

#endif  // ACER_UTIL_SAMPLING_H
