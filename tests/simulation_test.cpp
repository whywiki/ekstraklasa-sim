#include <gtest/gtest.h>

#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>

#include "simulation/many_seasons.hpp"
#include "simulation/season.hpp"

namespace {

using football::Game;
using football::RandomGenerator;
using football::Schedule;
using football::ScoreModel;
using football::Team;
using football::TeamId;

// makes teams with ids 0, 1, 2, ...
std::vector<Team> makeTeams(std::size_t count) {
  std::vector<Team> teams;
  for (TeamId id = 0; id < count; ++id) {
    teams.push_back(Team{.id = id, .name = "Team " + std::to_string(id)});
  }
  return teams;
}

// every team plays every other team at home once
Schedule makeTestSchedule(std::size_t teamCount) {
  Schedule schedule;
  for (TeamId home = 0; home < teamCount; ++home) {
    for (TeamId away = 0; away < teamCount; ++away) {
      if (home != away) {
        schedule.push_back(Game{.home = home, .away = away, .round = 1});
      }
    }
  }
  return schedule;
}

} // namespace

TEST(PlaySeason, ReturnsOneRowPerTeam) {
  const auto teams = makeTeams(4);
  RandomGenerator random(1);

  const auto table =
      football::playSeason(teams, makeTestSchedule(4), ScoreModel{}, random);

  EXPECT_EQ(table.size(), 4u);
}

TEST(PlaySeason, PlaysEveryGame) {
  const auto teams = makeTeams(2);
  // the last game has a team that doesn't exist, so playing it must fail
  const Schedule schedule{Game{.home = 0, .away = 1, .round = 1},
                          Game{.home = 0, .away = 99, .round = 2}};
  RandomGenerator random(1);

  EXPECT_THROW(
      (void)football::playSeason(teams, schedule, ScoreModel{}, random),
      std::runtime_error);
}

TEST(PlayManySeasons, CountsEverySeason) {
  const auto teams = makeTeams(4);

  const auto stats = football::playManySeasons(teams, makeTestSchedule(4),
                                               ScoreModel{}, 50, 1);

  EXPECT_EQ(stats.seasons(), 50u);
}

TEST(PlayManySeasons, SameSeedGivesSameResult) {
  const auto teams = makeTeams(4);
  const auto schedule = makeTestSchedule(4);

  const auto first =
      football::playManySeasons(teams, schedule, ScoreModel{}, 50, 7);
  const auto second =
      football::playManySeasons(teams, schedule, ScoreModel{}, 50, 7);

  for (TeamId team = 0; team < 4; ++team) {
    for (std::size_t position = 0; position < 4; ++position) {
      EXPECT_EQ(first.probability(team, position),
                second.probability(team, position));
    }
  }
}

TEST(PlayManySeasons, EachTeamAddsUpToOne) {
  const auto teams = makeTeams(4);

  const auto stats = football::playManySeasons(teams, makeTestSchedule(4),
                                               ScoreModel{}, 50, 3);

  for (TeamId team = 0; team < 4; ++team) {
    double total{0.0};
    for (std::size_t position = 0; position < 4; ++position) {
      total += stats.probability(team, position);
    }
    EXPECT_DOUBLE_EQ(total, 1.0);
  }
}

TEST(PlayManySeasons, SameResultOnAnyNumberOfThreads) {
  const auto teams = makeTeams(4);
  const auto schedule = makeTestSchedule(4);

  const auto oneThread =
      football::playManySeasons(teams, schedule, ScoreModel{}, 50, 7, 1);
  const auto fourThreads =
      football::playManySeasons(teams, schedule, ScoreModel{}, 50, 7, 4);

  for (TeamId team = 0; team < 4; ++team) {
    for (std::size_t position = 0; position < 4; ++position) {
      EXPECT_EQ(oneThread.probability(team, position),
                fourThreads.probability(team, position));
    }
  }
}

TEST(PlayManySeasons, CountsEverySeasonOnManyThreads) {
  const auto teams = makeTeams(4);
  const auto schedule = makeTestSchedule(4);

  // 50 seasons don't split evenly between 4 threads
  EXPECT_EQ(football::playManySeasons(teams, schedule, ScoreModel{}, 50, 1, 4)
                .seasons(),
            50u);
  // more threads than seasons
  EXPECT_EQ(football::playManySeasons(teams, schedule, ScoreModel{}, 3, 1, 8)
                .seasons(),
            3u);
  // 0 threads means 1 thread
  EXPECT_EQ(football::playManySeasons(teams, schedule, ScoreModel{}, 5, 1, 0)
                .seasons(),
            5u);
}
