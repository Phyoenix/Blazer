#ifndef ACER_UTIL_IMAGE_H
#define ACER_UTIL_IMAGE_H

#include <pbrt/util/color.h>
#include <pbrt/util/pstd.h>

namespace acer {

struct Image {
    int width = 0;
    int height = 0;
    pstd::vector<RGB> pixels;

    Image() = default;
    Image(int w, int h) : width(w), height(h), pixels(static_cast<size_t>(w) * h) {}

    RGB &operator()(int x, int y) { return pixels[y * width + x]; }
    const RGB &operator()(int x, int y) const { return pixels[y * width + x]; }

    void Clear(const RGB &c = {}) { std::fill(pixels.begin(), pixels.end(), c); }

    void AddPixel(int x, int y, const RGB &c) {
        if (x < 0 || x >= width || y < 0 || y >= height)
            return;
        (*this)(x, y) += c;
    }
};

bool WriteEXR(const pstd::string &path, const Image &image);
bool WritePNG(const pstd::string &path, const Image &image);

}  // namespace acer

#endif  // ACER_UTIL_IMAGE_H
