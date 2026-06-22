#ifndef ACER_UTIL_COLOR_H
#define ACER_UTIL_COLOR_H

#include <pbrt/pbrt.h>
#include <pbrt/util/math.h>

namespace acer {

struct RGB {
    Float r = 0, g = 0, b = 0;
    RGB() = default;
    RGB(Float r, Float g, Float b) : r(r), g(g), b(b) {}
    RGB operator+(const RGB &c) const { return {r + c.r, g + c.g, b + c.b}; }
    RGB operator*(Float s) const { return {r * s, g * s, b * s}; }
    RGB &operator+=(const RGB &c) {
        r += c.r;
        g += c.g;
        b += c.b;
        return *this;
    }
    friend RGB operator*(Float s, const RGB &c) { return c * s; }
};

struct XYZ {
    Float X = 0, Y = 0, Z = 0;
};

// CIE 1931 2-degree CMFs sampled at hero wavelengths (simplified matching).
inline XYZ SpectrumToXYZ(const Float values[NSpectrumSamples], const Float lambda[NSpectrumSamples]) {
    XYZ xyz{};
    for (int i = 0; i < NSpectrumSamples; ++i) {
        Float l = lambda[i];
        Float xBar = 0, yBar = 0, zBar = 0;
        if (l < 440) {
            xBar = 0.3f;
            yBar = 0.05f;
            zBar = 0.9f;
        } else if (l < 520) {
            xBar = 0.1f;
            yBar = 0.8f;
            zBar = 0.1f;
        } else if (l < 580) {
            xBar = 0.5f;
            yBar = 0.9f;
            zBar = 0.05f;
        } else {
            xBar = 0.7f;
            yBar = 0.3f;
            zBar = 0.0f;
        }
        xyz.X += values[i] * xBar;
        xyz.Y += values[i] * yBar;
        xyz.Z += values[i] * zBar;
    }
    return xyz;
}

inline RGB XYZToRGB(const XYZ &xyz) {
    return {3.2406f * xyz.X - 1.5372f * xyz.Y - 0.4986f * xyz.Z,
            -0.9689f * xyz.X + 1.8758f * xyz.Y + 0.0415f * xyz.Z,
            0.0557f * xyz.X - 0.2040f * xyz.Y + 1.0570f * xyz.Z};
}

inline Float SRGBGamma(Float v) {
    if (v <= 0.0031308f)
        return 12.92f * v;
    return 1.055f * std::pow(v, 1.0f / 2.4f) - 0.055f;
}

inline RGB ToSRGB(const RGB &c) {
    return {SRGBGamma(Clamp(c.r, 0.0f, 1.0f)), SRGBGamma(Clamp(c.g, 0.0f, 1.0f)),
            SRGBGamma(Clamp(c.b, 0.0f, 1.0f))};
}

}  // namespace acer

#endif  // ACER_UTIL_COLOR_H
