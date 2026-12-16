#include <gtest/gtest.h>

#include "score/score_model.hpp"

#include <array>
#include <iostream>
#include <stdexcept>

namespace {

football::Team makeTeam(football::TeamId id, double elo = 1500.0,
                        double homeBonus = 0.0, double form = 0.0,
                        double secondHalfStrength = 0.0) {
  return football::Team{
      .id = id,
      .name = "Team " + std::to_string(id),
      .elo = elo,
      .homeBonus = homeBonus,
      .form = form,
      .secondHalfStrength = secondHalfStrength,
  };
}

} // namespace

TEST(ScoreModel, PlayReturnsTheGameTeams) {
  const std::array teams = {
      makeTeam(1),
      makeTeam(2),
  };
  const football::Game game{.home = 1, .away = 2, .round = 1};
  football::RandomGenerator random(12345);

  const football::GameResult result =
      football::ScoreModel{}.play(game, teams, random, false);

  EXPECT_EQ(result.home, game.home);
  EXPECT_EQ(result.away, game.away);
  EXPECT_GE(result.homeGoals, 0);
  EXPECT_GE(result.awayGoals, 0);
}

TEST(ScoreModel, PlayThrowsForUnknownHomeTeam) {
  const std::array teams = {makeTeam(1)};
  const football::Game game{.home = 99, .away = 1, .round = 1};
  football::RandomGenerator random(12345);

  EXPECT_THROW(
      static_cast<void>(football::ScoreModel{}.play(game, teams, random, false)),
      std::runtime_error);
}

TEST(ScoreModel, PlayThrowsForUnknownAwayTeam) {
  const std::array teams = {makeTeam(1)};
  const football::Game game{.home = 1, .away = 99, .round = 1};
  football::RandomGenerator random(12345);

  EXPECT_THROW(
      static_cast<void>(football::ScoreModel{}.play(game, teams, random, false)),
      std::runtime_error);
}

TEST(ScoreModel, PlayThrowsForNegativeHomeForm) {
  const std::array teams = {
      makeTeam(1, 1500.0, 0.0, -1.0),
      makeTeam(2),
  };
  const football::Game game{.home = 1, .away = 2, .round = 1};
  football::RandomGenerator random(12345);

  EXPECT_THROW(
      static_cast<void>(football::ScoreModel{}.play(game, teams, random, false)),
      std::runtime_error);
}

TEST(ScoreModel, PlayThrowsForNegativeAwayForm) {
  const std::array teams = {
      makeTeam(1),
      makeTeam(2, 1500.0, 0.0, -1.0),
  };
  const football::Game game{.home = 1, .away = 2, .round = 1};
  football::RandomGenerator random(12345);

  EXPECT_THROW(
      static_cast<void>(football::ScoreModel{}.play(game, teams, random, false)),
      std::runtime_error);
}

TEST(ScoreModel, PlayIsReproducibleWithTheSameSeed) {
  const std::array teams = {
      makeTeam(1, 1700.0, 50.0, 10.0, 25.0),
      makeTeam(2, 1400.0, 0.0, 0.0, -25.0),
  };
  const football::Game game{.home = 1, .away = 2, .round = 1};
  football::RandomGenerator firstRandom(42);
  football::RandomGenerator secondRandom(42);

  const football::GameResult first =
      football::ScoreModel{}.play(game, teams, firstRandom, false);
  const football::GameResult second =
      football::ScoreModel{}.play(game, teams, secondRandom, false);

  EXPECT_EQ(first.homeGoals, second.homeGoals);
  EXPECT_EQ(first.awayGoals, second.awayGoals);
}

TEST(ScoreModel, ReportsWinsAcrossRepeatedGames) {
  const std::array teams = {
      makeTeam(1, 2300.0),
      makeTeam(2, 700.0),
  };
  const football::Game game{.home = 1, .away = 2, .round = 1};
  football::RandomGenerator random(2024);
  football::ScoreModel model;

  int homeWins = 0;
  int awayWins = 0;
  int draws = 0;
  for (int i = 0; i < 100; ++i) {
    const football::GameResult result = model.play(game, teams, random, false);
    if (result.homeGoals > result.awayGoals) {
      ++homeWins;
    } else if (result.awayGoals > result.homeGoals) {
      ++awayWins;
    } else {
      ++draws;
    }
  }

  std::cout << "Results across 100 games: home (2300 elo) wins=" << homeWins
            << ", away (700 elo) wins=" << awayWins << ", draws=" << draws
            << '\n';
}
