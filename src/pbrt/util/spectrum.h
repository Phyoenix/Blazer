#ifndef ACER_UTIL_SPECTRUM_H
#define ACER_UTIL_SPECTRUM_H

#include <pbrt/pbrt.h>
#include <pbrt/util/color.h>
#include <pbrt/util/math.h>
#include <pbrt/util/rng.h>
#include <pbrt/util/sampling.h>
#include <pbrt/util/tagged_pointer.h>

namespace acer {

class SampledWavelengths {
  public:
    Float lambda[NSpectrumSamples]{};
    bool secondaryTerminated = false;

    static SampledWavelengths SampleUniform(Float u) {
        SampledWavelengths sw;
        sw.lambda[0] = Lerp(u, LambdaMin, LambdaMax);
        for (int i = 1; i < NSpectrumSamples; ++i)
            sw.lambda[i] = sw.lambda[0] + (i * (LambdaMax - LambdaMin) / NSpectrumSamples);
        for (int i = 0; i < NSpectrumSamples; ++i)
            if (sw.lambda[i] > LambdaMax)
                sw.lambda[i] = LambdaMin + (sw.lambda[i] - LambdaMax);
        return sw;
    }

    static SampledWavelengths SampleVisible(Float u) {
        return SampleUniform(u);
    }
};

class SampledSpectrum {
  public:
    Float values[NSpectrumSamples]{};

    SampledSpectrum() = default;
    explicit SampledSpectrum(Float v) {
        for (int i = 0; i < NSpectrumSamples; ++i)
            values[i] = v;
    }

    SampledSpectrum operator+(const SampledSpectrum &s) const {
        SampledSpectrum r = *this;
        return r += s;
    }
    SampledSpectrum &operator+=(const SampledSpectrum &s) {
        for (int i = 0; i < NSpectrumSamples; ++i)
            values[i] += s.values[i];
        return *this;
    }
    SampledSpectrum operator*(Float a) const {
        SampledSpectrum r = *this;
        for (int i = 0; i < NSpectrumSamples; ++i)
            r.values[i] *= a;
        return r;
    }
    SampledSpectrum &operator*=(Float a) {
        for (int i = 0; i < NSpectrumSamples; ++i)
            values[i] *= a;
        return *this;
    }
    SampledSpectrum operator*(const SampledSpectrum &s) const {
        SampledSpectrum r;
        for (int i = 0; i < NSpectrumSamples; ++i)
            r.values[i] = values[i] * s.values[i];
        return r;
    }
    friend SampledSpectrum operator*(Float a, const SampledSpectrum &s) { return s * a; }

    Float Average() const {
        Float sum = 0;
        for (int i = 0; i < NSpectrumSamples; ++i)
            sum += values[i];
        return sum / NSpectrumSamples;
    }

    Float Y(const SampledWavelengths &) const { return Average(); }

    RGB ToRGB(const SampledWavelengths &lambda) const {
        XYZ xyz = SpectrumToXYZ(values, lambda.lambda);
        return XYZToRGB(xyz);
    }
};

class ConstantSpectrum {
  public:
    Float value;
    explicit ConstantSpectrum(Float v = 0) : value(v) {}
    SampledSpectrum Sample(const SampledWavelengths &) const { return SampledSpectrum(value); }
    Float MaxValue() const { return value; }
};

class RGBAlbedoSpectrum {
  public:
    RGB rgb;
    RGBAlbedoSpectrum(const RGB &c) : rgb(c) {}
    SampledSpectrum Sample(const SampledWavelengths &lambda) const {
        SampledSpectrum s;
        for (int i = 0; i < NSpectrumSamples; ++i) {
            Float t = (lambda.lambda[i] - LambdaMin) / (LambdaMax - LambdaMin);
            s.values[i] = Lerp(t, rgb.r, rgb.g);
        }
        return s;
    }
    Float MaxValue() const { return std::max({rgb.r, rgb.g, rgb.b}); }
};

class RGBIlluminantSpectrum {
  public:
    RGB rgb;
    RGBIlluminantSpectrum(const RGB &c) : rgb(c) {}
    SampledSpectrum Sample(const SampledWavelengths &lambda) const {
        SampledSpectrum s;
        for (int i = 0; i < NSpectrumSamples; ++i) {
            Float t = (lambda.lambda[i] - LambdaMin) / (LambdaMax - LambdaMin);
            s.values[i] = Lerp(t, rgb.r, rgb.b);
        }
        return s;
    }
    Float MaxValue() const { return std::max({rgb.r, rgb.g, rgb.b}); }
};

using Spectrum = TaggedPointer<ConstantSpectrum, RGBAlbedoSpectrum, RGBIlluminantSpectrum>;

inline SampledSpectrum SampleSpectrum(Spectrum spec, const SampledWavelengths &lambda) {
    return spec.Visit([&](const auto &s) { return s.Sample(lambda); });
}

inline Float MaxSpectrumValue(Spectrum spec) {
    return spec.Visit([&](const auto &s) { return s.MaxValue(); });
}

inline SampledSpectrum RGBToSampledSpectrum(const RGB &rgb, const SampledWavelengths &lambda) {
    return RGBAlbedoSpectrum(rgb).Sample(lambda);
}

}  // namespace acer

#endif  // ACER_UTIL_SPECTRUM_H
