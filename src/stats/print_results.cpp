#include "stats/print_results.hpp"

#include <algorithm>
#include <format>
#include <string>

namespace football {

void printResults(const PositionStats &stats, std::span<const Team> teams,
                  std::ostream &out, std::size_t relegatedTeams) {
  // the name column is as wide as the longest name
  std::size_t nameWidth{4}; // "Team"
  for (const auto &team : teams) {
    nameWidth = std::max(nameWidth, team.name.size());
  }

  // header: Team, 1, 2, 3, ..., Relegated
  std::string header{std::format("{:<{}}", "Team", nameWidth)};
  for (std::size_t position = 1; position <= stats.teamCount(); ++position) {
    header += std::format("{:>7}", position);
  }
  header += std::format("{:>11}", "Relegated");
  out << header << '\n';

  // one row per team, chances in percent
  for (const auto &team : teams) {
    std::string row{std::format("{:<{}}", team.name, nameWidth)};
    for (std::size_t position = 0; position < stats.teamCount(); ++position) {
      row += std::format("{:>6.1f}%",
                         100.0 * stats.probability(team.id, position));
    }
    row += std::format("{:>10.1f}%",
                       100.0 * stats.relegationChance(team.id, relegatedTeams));
    out << row << '\n';
  }
}

} // namespace football
