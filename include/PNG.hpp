#ifndef __prog_PNG_hpp__
#define __prog_PNG_hpp__

#include "Image.hpp"
#include <iostream>
#include <string>

namespace prog {
Image* loadFromPNG(const std::string& file);

void saveToPNG(const std::string& file, const Image* img);

bool comparePNG(const std::string& file1, const std::string& file2);
} // namespace prog
#endif
