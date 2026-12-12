#include <gtest/gtest.h>

#include <initializer_list>
#include <stdexcept>
#include <vector>

#include "stats/position_stats.hpp"

namespace {

using football::PositionStats;
using football::TableRow;
using football::TeamId;

// makes a final table where teams finished in the given order
std::vector<TableRow> finalTable(std::initializer_list<TeamId> order) {
  std::vector<TableRow> table;
  for (const auto team : order) {
    table.push_back(TableRow{.team = team});
  }
  return table;
}

} // namespace

TEST(PositionStats, NewStatsAreEmpty) {
  const PositionStats stats(4);
  EXPECT_EQ(stats.seasons(), 0u);
  EXPECT_EQ(stats.probability(0, 0), 0.0);
}

TEST(PositionStats, CountsFinalPositions) {
  PositionStats stats(4);
  stats.add(finalTable({0, 1, 2, 3}));
  stats.add(finalTable({0, 1, 2, 3}));
  stats.add(finalTable({0, 1, 2, 3}));
  stats.add(finalTable({1, 0, 2, 3}));

  EXPECT_EQ(stats.seasons(), 4u);
  EXPECT_DOUBLE_EQ(stats.probability(0, 0), 0.75);
  EXPECT_DOUBLE_EQ(stats.probability(0, 1), 0.25);
  EXPECT_DOUBLE_EQ(stats.probability(1, 0), 0.25);
  EXPECT_DOUBLE_EQ(stats.probability(3, 3), 1.0);
}

TEST(PositionStats, EachTeamAddsUpToOne) {
  PositionStats stats(3);
  stats.add(finalTable({0, 1, 2}));
  stats.add(finalTable({2, 0, 1}));
  stats.add(finalTable({1, 2, 0}));

  for (TeamId team = 0; team < 3; ++team) {
    double total{0.0};
    for (std::size_t position = 0; position < 3; ++position) {
      total += stats.probability(team, position);
    }
    EXPECT_DOUBLE_EQ(total, 1.0);
  }
}

TEST(PositionStats, AddRejectsWrongTableSize) {
  PositionStats stats(4);
  EXPECT_THROW(stats.add(finalTable({0, 1, 2})), std::invalid_argument);
}
