#ifndef ACER_PBRT_H
#define ACER_PBRT_H

#include <cstddef>
#include <cstdint>
#include <memory>
#include <memory_resource>
#include <string>

#if defined(_WIN32)
#define ACER_IS_WINDOWS 1
#endif

#if defined(__CUDA_ARCH__)
#define ACER_IS_GPU_CODE 1
#endif

#if defined(ACER_BUILD_GPU_RENDERER) && defined(__CUDACC__)
#define ACER_CPU_GPU __host__ __device__
#define ACER_GPU __device__
#else
#define ACER_CPU_GPU
#define ACER_GPU
#endif

namespace acer {

using Float = float;

using Allocator = std::pmr::polymorphic_allocator<std::byte>;

inline constexpr Float Pi = 3.14159265358979323846f;
inline constexpr Float InvPi = 1.0f / Pi;
inline constexpr Float Inv2Pi = 1.0f / (2.0f * Pi);
inline constexpr Float Inv4Pi = 1.0f / (4.0f * Pi);

inline constexpr Float LambdaMin = 360.0f;
inline constexpr Float LambdaMax = 830.0f;
inline constexpr int NSpectrumSamples = 4;

}  // namespace acer

#endif  // ACER_PBRT_H
