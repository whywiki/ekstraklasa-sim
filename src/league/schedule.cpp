#include "league/schedule.hpp"

namespace football {

Schedule makeSchedule(std::size_t teamCount) {
  // empty score vector
  Schedule schedule;

  // if teamCount is less than 2 - impossible to play a match - return
  if (teamCount < 2) {
    return schedule;
  }

  // every team hosts every other team once
  for (TeamId home = 0; home < teamCount; ++home) {
    for (TeamId away = 0; away < teamCount; ++away) {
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
