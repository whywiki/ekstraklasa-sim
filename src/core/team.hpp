#pragma once

#include <string>

#include "core/types.hpp"

namespace football {

// team data read from the input file. Doesn't change during a run
struct Team {
  TeamId id{0};
  std::string name;
  double elo{1500.0};               // strength rating
  double homeBonus{0.0};            // extra strength when playing at home
  double form{0.0};                 // how well they've been playing recently
  double secondHalfStrength{0.0};   // how well they play in the second half
};

} // namespace football
