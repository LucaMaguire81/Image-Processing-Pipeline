#include "Image.hpp"

namespace prog {
    Image::Image(int w, int h, const Color &fill) : width_(w), height_(h) {
        // An image must have non-negative dimensions; anything else becomes 0x0.
        if (w > 0 && h > 0) {
            image.resize(h, std::vector<Color>(w, fill));
        } else {
            width_ = 0;
            height_ = 0;
        }
    }

    Image::~Image() {
    }

    int Image::width() const {
        return width_;
    }

    int Image::height() const {
        return height_;
    }

    Color &Image::at(int x, int y) {
		return image[y][x];
    }

    const Color &Image::at(int x, int y) const {
        return image[y][x];
    }
}
