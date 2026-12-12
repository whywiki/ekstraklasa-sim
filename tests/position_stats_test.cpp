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

TEST(PositionStats, MergeAddsCounts) {
  PositionStats first(3);
  first.add(finalTable({0, 1, 2}));

  PositionStats second(3);
  second.add(finalTable({1, 0, 2}));
  second.add(finalTable({1, 0, 2}));
  second.add(finalTable({1, 0, 2}));

  first.merge(second);

  EXPECT_EQ(first.seasons(), 4u);
  EXPECT_DOUBLE_EQ(first.probability(0, 0), 0.25);
  EXPECT_DOUBLE_EQ(first.probability(1, 0), 0.75);
}

TEST(PositionStats, MergeRejectsDifferentTeamCount) {
  PositionStats first(3);
  const PositionStats second(4);
  EXPECT_THROW(first.merge(second), std::invalid_argument);
}

TEST(PositionStats, RelegationChanceUsesLastPlaces) {
  PositionStats stats(5);
  stats.add(finalTable({0, 1, 2, 3, 4}));
  stats.add(finalTable({0, 1, 4, 3, 2}));

  EXPECT_DOUBLE_EQ(stats.relegationChance(0), 0.0);    // always first
  EXPECT_DOUBLE_EQ(stats.relegationChance(1), 0.0);    // always second
  EXPECT_DOUBLE_EQ(stats.relegationChance(4), 1.0);    // always in last 3
  EXPECT_DOUBLE_EQ(stats.relegationChance(4, 1), 0.5); // last once
}

TEST(PositionStats, AveragePosition) {
  PositionStats stats(3);
  stats.add(finalTable({0, 1, 2}));
  stats.add(finalTable({1, 0, 2}));

  EXPECT_DOUBLE_EQ(stats.averagePosition(0), 1.5); // 1st and 2nd
  EXPECT_DOUBLE_EQ(stats.averagePosition(1), 1.5); // 2nd and 1st
  EXPECT_DOUBLE_EQ(stats.averagePosition(2), 3.0); // always 3rd
}
