#include <pbrt/util/image.h>

#include <algorithm>
#include <cmath>
#include <fstream>
#include <vector>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

#ifdef ACER_HAS_OPENEXR
#include <OpenEXR/ImfOutputFile.h>
#include <OpenEXR/ImfChannelList.h>
#include <OpenEXR/ImfHeader.h>
#include <OpenEXR/ImfFrameBuffer.h>
using namespace Imf;
using namespace Imath;
#endif

namespace acer {

bool WritePNG(const pstd::string &path, const Image &image) {
    std::vector<unsigned char> bytes(static_cast<size_t>(image.width) * image.height * 3);
    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            RGB c = ToSRGB(image(x, y));
            size_t i = static_cast<size_t>(3 * (y * image.width + x));
            bytes[i + 0] = static_cast<unsigned char>(Clamp(c.r, 0.0f, 1.0f) * 255.0f + 0.5f);
            bytes[i + 1] = static_cast<unsigned char>(Clamp(c.g, 0.0f, 1.0f) * 255.0f + 0.5f);
            bytes[i + 2] = static_cast<unsigned char>(Clamp(c.b, 0.0f, 1.0f) * 255.0f + 0.5f);
        }
    }
    return stbi_write_png(path.c_str(), image.width, image.height, 3, bytes.data(), image.width * 3) != 0;
}

bool WriteEXR(const pstd::string &path, const Image &image) {
#ifdef ACER_HAS_OPENEXR
    std::vector<float> r(static_cast<size_t>(image.width) * image.height);
    std::vector<float> g(static_cast<size_t>(image.width) * image.height);
    std::vector<float> b(static_cast<size_t>(image.width) * image.height);
    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            size_t i = static_cast<size_t>(y * image.width + x);
            r[i] = image(x, y).r;
            g[i] = image(x, y).g;
            b[i] = image(x, y).b;
        }
    }
    Header header(image.width, image.height);
    header.channels().insert("R", Channel(FLOAT));
    header.channels().insert("G", Channel(FLOAT));
    header.channels().insert("B", Channel(FLOAT));
    FrameBuffer frameBuffer;
    frameBuffer.insert("R", Slice(FLOAT, reinterpret_cast<char *>(r.data()), sizeof(float), sizeof(float) * image.width));
    frameBuffer.insert("G", Slice(FLOAT, reinterpret_cast<char *>(g.data()), sizeof(float), sizeof(float) * image.width));
    frameBuffer.insert("B", Slice(FLOAT, reinterpret_cast<char *>(b.data()), sizeof(float), sizeof(float) * image.width));
    try {
        OutputFile file(path.c_str(), header);
        file.setFrameBuffer(frameBuffer);
        file.writePixels(image.height);
        return true;
    } catch (...) {
        return false;
    }
#else
    pstd::string pngPath = path;
    if (pngPath.size() > 4 && pngPath.substr(pngPath.size() - 4) == ".exr")
        pngPath = pngPath.substr(0, pngPath.size() - 4) + ".png";
    return WritePNG(pngPath, image);
#endif
}

}  // namespace acer
