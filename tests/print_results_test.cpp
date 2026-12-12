#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <vector>

#include "stats/print_results.hpp"

namespace {

using football::PositionStats;
using football::TableRow;
using football::Team;

const std::vector<Team> teams{Team{.id = 0, .name = "Lions"},
                              Team{.id = 1, .name = "Tigers"}};

// teams 0 and 1, finishing in the given order
std::vector<TableRow> finalTable(football::TeamId first,
                                 football::TeamId second) {
  return {TableRow{.team = first}, TableRow{.team = second}};
}

// prints the stats and returns what was printed
std::string print(const PositionStats &stats) {
  std::ostringstream out;
  football::printResults(stats, teams, out, 1);
  return out.str();
}

} // namespace

TEST(PrintResults, PrintsHeader) {
  const PositionStats stats(2);
  const auto text = print(stats);

  const auto firstLine = text.substr(0, text.find('\n'));
  EXPECT_EQ(firstLine, "Team        1      2  Relegated   Avg");
}

TEST(PrintResults, PrintsOneRowPerTeam) {
  PositionStats stats(2);
  stats.add(finalTable(0, 1));
  stats.add(finalTable(0, 1));
  stats.add(finalTable(0, 1));
  stats.add(finalTable(1, 0));

  EXPECT_EQ(print(stats), "Team        1      2  Relegated   Avg\n"
                          "Lions   75.0%  25.0%      25.0%  1.25\n"
                          "Tigers  25.0%  75.0%      75.0%  1.75\n");
}

TEST(PrintResults, BestTeamComesFirst) {
  PositionStats stats(2);
  stats.add(finalTable(1, 0)); // Tigers win

  EXPECT_EQ(print(stats), "Team        1      2  Relegated   Avg\n"
                          "Tigers 100.0%   0.0%       0.0%  1.00\n"
                          "Lions    0.0% 100.0%     100.0%  2.00\n");
}

TEST(WriteResultsCsv, WritesSortedRows) {
  PositionStats stats(2);
  stats.add(finalTable(1, 0));
  stats.add(finalTable(1, 0));
  stats.add(finalTable(1, 0));
  stats.add(finalTable(0, 1));

  std::ostringstream out;
  football::writeResultsCsv(stats, teams, out, 1);

  EXPECT_EQ(out.str(), "team,1,2,relegated,average\n"
                       "Tigers,0.7500,0.2500,0.2500,1.25\n"
                       "Lions,0.2500,0.7500,0.7500,1.75\n");
}
