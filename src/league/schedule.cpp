#include "league/schedule.hpp"

namespace football {

Schedule makeSchedule(std::size_t teamCount) {
  // TODO(sylwia): build all rounds

  // empty score vector
  Schedule schedule;

    // if teamCount is less than 2 - impossible to play a match - return
  if (teamCount < 2) {
    return schedule;
  }

  for (TeamId home = 0; home < teamCount; ++home) { // loop going through the match hosts
    for (TeamId away = 0; away < teamCount; ++away) { // loop going through guests 
      // team can't play against itself
      if (home == away) {
        continue;
      }

      // put the match into the vector
      schedule.push_back(Game{home, away, 1});
    }
  }

  return schedule;
}

} // namespace football
