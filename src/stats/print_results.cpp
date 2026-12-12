#include "stats/print_results.hpp"

#include <algorithm>
#include <format>
#include <string>
#include <vector>

namespace football {

namespace {

// teams sorted by average position, best first.
// Teams with the same average keep their order from the file
std::vector<Team> sortedTeams(const PositionStats &stats,
                              std::span<const Team> teams) {
  std::vector<Team> sorted(teams.begin(), teams.end());
  std::ranges::stable_sort(sorted, {}, [&stats](const Team &team) {
    return stats.averagePosition(team.id);
  });
  return sorted;
}

} // namespace

void printResults(const PositionStats &stats, std::span<const Team> teams,
                  std::ostream &out, std::size_t relegatedTeams) {
  // the name column is as wide as the longest name
  std::size_t nameWidth{4}; // "Team"
  for (const auto &team : teams) {
    nameWidth = std::max(nameWidth, team.name.size());
  }

  // header: Team, 1, 2, 3, ..., Relegated, Avg
  std::string header{std::format("{:<{}}", "Team", nameWidth)};
  for (std::size_t position = 1; position <= stats.teamCount(); ++position) {
    header += std::format("{:>7}", position);
  }
  header += std::format("{:>11}{:>6}", "Relegated", "Avg");
  out << header << '\n';

  // one row per team, chances in percent
  for (const auto &team : sortedTeams(stats, teams)) {
    std::string row{std::format("{:<{}}", team.name, nameWidth)};
    for (std::size_t position = 0; position < stats.teamCount(); ++position) {
      row += std::format("{:>6.1f}%",
                         100.0 * stats.probability(team.id, position));
    }
    row += std::format("{:>10.1f}%",
                       100.0 * stats.relegationChance(team.id, relegatedTeams));
    row += std::format("{:>6.2f}", stats.averagePosition(team.id));
    out << row << '\n';
  }
}

void writeResultsCsv(const PositionStats &stats, std::span<const Team> teams,
                     std::ostream &out, std::size_t relegatedTeams) {
  // header: team,1,2,3,...,relegated,average
  out << "team";
  for (std::size_t position = 1; position <= stats.teamCount(); ++position) {
    out << ',' << position;
  }
  out << ",relegated,average\n";

  for (const auto &team : sortedTeams(stats, teams)) {
    out << team.name;
    for (std::size_t position = 0; position < stats.teamCount(); ++position) {
      out << std::format(",{:.4f}", stats.probability(team.id, position));
    }
    out << std::format(",{:.4f},{:.2f}\n",
                       stats.relegationChance(team.id, relegatedTeams),
                       stats.averagePosition(team.id));
  }
}

} // namespace football
