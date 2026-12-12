#include "simulation/season.hpp"

namespace football {

std::vector<TableRow> playSeason(std::span<const Team> teams,
                                 const Schedule &schedule,
                                 const ScoreModel &model,
                                 RandomGenerator &random) {
  LeagueTable table(teams.size());
  for (const auto &game : schedule) {
    table.add(model.play(game, teams, random));
  }
  return table.sorted();
}

} // namespace football
