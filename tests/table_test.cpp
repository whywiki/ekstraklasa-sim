#include "input/team_loader.hpp"
#include "league/schedule.hpp"
#include "league/table.hpp"
#include <fstream>
#include <gtest/gtest.h>

TEST(LeagueTable, NewTableHasOneRowPerTeam) {
  const football::LeagueTable table(18);
  EXPECT_EQ(table.sorted().size(), 18u);
}

TEST(LeagueTable, NewTableStartsAtZero) {
  const football::LeagueTable table(4);
  for (const auto &row : table.sorted()) {
    EXPECT_EQ(row.points, 0);
    EXPECT_EQ(row.gamesPlayed, 0);
  }
}

// test of table - checks if after a won match the team gets 3 points, gets to
// the 1st position of sorted() and if it has 0 again after reset()
TEST(LeagueTable, AddSortsAndResets) {
  football::LeagueTable table(2);
  table.add(football::GameResult{0, 1, 2, 1}); // team 0 wins 2:1

  auto rows = table.sorted();
  EXPECT_EQ(rows[0].team, 0u);
  EXPECT_EQ(rows[0].points, 3);
  EXPECT_EQ(rows[1].points, 0);

  table.reset();
  EXPECT_EQ(table.sorted()[0].points, 0);
}

// test of makeSchedule - checks if for all 18 teams there is 18x17=306 matches
// created and if no team plays a game with itself
TEST(Schedule, CreatesAllMatchesFor18Teams) {
  auto games = football::makeSchedule(18);
  EXPECT_EQ(games.size(), 306u);
  for (const auto &g : games) {
    EXPECT_NE(g.home, g.away);
  }
}

// test of CSV reader (loadTeams) - write a small csv file, read it through
// loadTeams and check if the name is correct also checks if theres an error if
// the file doesnt exist (why create CSV file?): ctest runs from /build folder
// so the path "data/teams.csv" could not find the file
TEST(TeamLoader, LoadsValidCsvAndRejectsMissingFile) {
  std::ofstream tmp("test_teams.csv");
  tmp << "name,elo,home_bonus,form,second_half_strength\n";
  tmp << "Lech Poznan,1672,60,0,0\n";
  tmp.close();

  auto result = football::loadTeams("test_teams.csv");
  ASSERT_TRUE(
      result.has_value()); // if loadTeams returns an error, test will stop
                           // instead of ending the run at result->size()
  EXPECT_EQ(result->size(), 1u);
  EXPECT_EQ((*result)[0].name, "Lech Poznan");
  EXPECT_DOUBLE_EQ((*result)[0].elo, 1672.0);

  EXPECT_FALSE(football::loadTeams("no_such_file.csv").has_value());
}

// edge cases tests:

// draw in the table (1:1) - checks if in case of draw both teams get +1 point
// and +1 draw (and +0 wins/loses)
TEST(LeagueTable, DrawGivesOnePointToEachTeam) {
  football::LeagueTable table(2);
  table.add(football::GameResult{0, 1, 1, 1});

  auto rows = table.sorted();
  EXPECT_EQ(rows[0].points, 1);
  EXPECT_EQ(rows[0].draws, 1);
  EXPECT_EQ(rows[1].points, 1);
  EXPECT_EQ(rows[1].draws, 1);
}

// point draw - sorting by goals balance - team 0 wins 1:0 (+3 pts, goal balance
// +1), team 2 wins 3:0 (+3 pts, goal balance +3) checks if the lambda in
// sorted() will put team 2 on the 1st place despite the same amount of points
TEST(LeagueTable, SortsByGoalDifferenceWhenPointsAreEqual) {
  football::LeagueTable table(4);
  table.add(football::GameResult{0, 1, 1, 0}); // team 0: 3 pts, balance +1
  table.add(football::GameResult{2, 3, 3, 0}); // team 2: 3 pts, balance +3

  auto rows = table.sorted();
  EXPECT_EQ(rows[0].team, 2u);
  EXPECT_EQ(rows[1].team, 0u);
}

// too little teams and broken CSV file test
// checks if makeSchedule(1) doesnt create a match (because 1 team cant play
// against itself) and checks if a cut line in CSV will throw an error
// (!result.has_value()) instead of crashing the program
TEST(EdgeCases, TooFewTeamsAndBrokenCsv) {
  EXPECT_TRUE(football::makeSchedule(1).empty());

  std::ofstream bad("bad_teams.csv");
  bad << "name,elo,home_bonus,form,second_half_strength\n";
  bad << "Lech Poznan,1672\n"; // columns missing!
  bad.close();

  auto result = football::loadTeams("bad_teams.csv");
  EXPECT_FALSE(result.has_value());
}

// checks round number
TEST(Schedule, Has34RoundsWith9GamesEach) {
  auto games = football::makeSchedule(18);
  std::vector<int> gamesInRound(35, 0); // indexes 1..34

  for (const auto &g : games) {
    ASSERT_GE(g.round, 1);
    ASSERT_LE(g.round, 34);
    gamesInRound[g.round]++;
  }

  for (int r = 1; r <= 34; ++r) {
    EXPECT_EQ(gamesInRound[r], 9);
  }
}