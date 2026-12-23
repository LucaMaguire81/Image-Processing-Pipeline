//
// Created by mestre on 15/5/2025.
//

#ifndef ADD_HPP
#define ADD_HPP

#include "Color.hpp"
#include "Command.hpp"
#include "Image.hpp"
#include <string>

namespace prog {
namespace command {
class Add : public Command {
  public:
    Add(std::string filename, Color neutral, int x, int y);

    ~Add();

    Image* apply(Image* img) override;

    std::string toString() const override;

  private:
    std::string filename;
    Color neutral;
    int target_x;
    int target_y;
};
} // namespace command
} // namespace prog

#endif // ADD_HPP
