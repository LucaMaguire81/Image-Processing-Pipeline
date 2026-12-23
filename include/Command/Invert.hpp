//
// Created by Lucas on 15/5/2025.
//

#ifndef INVERT_HPP
#define INVERT_HPP

#include "Color.hpp"
#include "Command.hpp"
#include "Image.hpp"

namespace prog {
namespace command {
class Invert : public Command {
  public:
    Invert();

    ~Invert();

    Image* apply(Image* img) override;

    std::string toString() const override;
};
} // namespace command
} // namespace prog
#endif // INVERT_HPP
