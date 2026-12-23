//
// Created by mestre on 10/5/25.
//

#ifndef V_MIRROR_HPP
#define V_MIRROR_HPP

#include "Color.hpp"
#include "Command.hpp"
#include "Image.hpp"

namespace prog {
namespace command {
class v_mirror : public Command {
  public:
    v_mirror();

    ~v_mirror();

    Image* apply(Image* img) override;

    std::string toString() const override;
};
} // namespace command
} // namespace prog

#endif // V_MIRROR_HPP
