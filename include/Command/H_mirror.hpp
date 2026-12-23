//
// Created by mestre on 10/5/2025.
//

#ifndef H_MIRROR_HPP
#define H_MIRROR_HPP

#include "Color.hpp"
#include "Command.hpp"
#include "Image.hpp"

namespace prog {
namespace command {
class h_mirror : public Command {
  public:
    h_mirror();

    ~h_mirror();

    Image* apply(Image* img) override;

    std::string toString() const override;
};
} // namespace command
} // namespace prog

#endif // H_MIRROR_HPP
