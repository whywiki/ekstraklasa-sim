#include "simulation/season.hpp"

namespace football {

std::vector<TableRow> playSeason(std::span<const Team> teams,
                                 const Schedule &schedule,
                                 const ScoreModel &model,
                                 RandomGenerator &random) {
  LeagueTable table(teams.size());
  for (std::size_t i = 0; i < schedule.size(); i++) {
    table.add(model.play(schedule[i], teams, random, i >= (schedule.size() / 2)));
  }
  return table.sorted();
}

} // namespace football
