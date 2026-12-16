#include "league/schedule.hpp"
#include <algorithm>

namespace football {

Schedule makeSchedule(std::size_t teamCount) {
  // empty score vector
  Schedule schedule;

  // if teamCount is less than 2 or the nb of teams is an odd number -
  // impossible to play matches - return
  if (teamCount < 2 || teamCount % 2 != 0) {
    return {};
  }

  int roundsPerHalf = static_cast<int>(teamCount - 1); // nb of rounds in 1 half

  // make vector with the rotating teams and populate it
  std::vector<TeamId> rotating;
  for (TeamId id = 1; id < teamCount; ++id) {
    rotating.push_back(id);
  }

  for (int round = 1; round <= roundsPerHalf;
       ++round) { // loop through 1..17 queue
    // match n1 -> static team (TeamId=0) against the 1st rotating team (1st in
    // rotating vector)

    if (round % 2 == 0) {
      schedule.push_back(Game{rotating[0], 0, round});
    } else {
      schedule.push_back(Game{0, rotating[0], round});
    }

    // other 8 matches - pairs rotating[i] with rotating[teamCount - 1 - i]
    // so: 1st with last, 2nd with 1 before the last, etc.
    for (std::size_t i = 1; i < teamCount / 2; ++i) {
      schedule.push_back(Game{rotating[i], rotating[teamCount - 1 - i], round});
    }
    // end of loop rotation of the vector so we get new pairs next queue
    std::rotate(rotating.begin(), rotating.begin() + 1, rotating.end());
  }

  // 2nd half of the season
  std::size_t firstHalfCount = schedule.size();

  for (std::size_t i = 0; i < firstHalfCount; ++i) {
    // take each match from the 1st half and make its rematch
    auto g = schedule[i];
    schedule.push_back(Game{g.away, g.home, g.round + roundsPerHalf});
  }

  return schedule;
}

} // namespace football
