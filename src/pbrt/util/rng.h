#ifndef ACER_UTIL_RNG_H
#define ACER_UTIL_RNG_H

#include <pbrt/pbrt.h>

#include <cstdint>

namespace acer {

// PCG32 — matches pbrt's lightweight RNG style for reproducible tests.
class RNG {
  public:
    RNG() : state(0x853c49e6748fea9bULL), inc(0xda3e39cb94b95bdbULL) {}
    explicit RNG(uint64_t seed) {
        state = 0;
        inc = (seed << 1u) | 1u;
        UniformUInt32();
        state += 0x853c49e6748fea9bULL;
        UniformUInt32();
    }

    uint32_t UniformUInt32() {
        uint64_t old = state;
        state = old * 6364136223846793005ULL + inc;
        uint32_t xorshifted = static_cast<uint32_t>(((old >> 18u) ^ old) >> 27u);
        uint32_t rot = static_cast<uint32_t>(old >> 59u);
        return (xorshifted >> rot) | (xorshifted << ((-rot) & 31));
    }

    Float UniformFloat() {
        return (UniformUInt32() + 0.5f) * (1.0f / 4294967296.0f);
    }

    uint64_t UniformUInt64() {
        return (static_cast<uint64_t>(UniformUInt32()) << 32) | UniformUInt32();
    }

  private:
    uint64_t state;
    uint64_t inc;
};

}  // namespace acer

#endif  // ACER_UTIL_RNG_H
