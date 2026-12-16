#include "score/score_model.hpp"

#include <stdexcept>
#include <format>

namespace football {

GameResult ScoreModel::play(const Game &game,
                            [[maybe_unused]] std::span<const Team> teams,
                            [[maybe_unused]] RandomGenerator &random,
                            [[maybe_unused]] bool isSecondHalf) const {

  constexpr auto BASE_GOALS{1.35};
  constexpr auto ELO_DIVISOR{800.0};

  // Find teams
  const auto homeIt{std::ranges::find(teams, game.home, &Team::id)};
  const auto awayIt{std::ranges::find(teams, game.away, &Team::id)};

  if (homeIt == teams.end() || awayIt == teams.end()) {
    throw std::runtime_error("Game references an unknown team");
  }

  const auto &home{*homeIt};
  const auto &away{*awayIt};

  if (home.form < 0) {
    throw std::runtime_error(std::format("Team {} form must be > 0 ({})", home.name, home.form));
  }
  if (away.form < 0) {
    throw std::runtime_error(std::format("Team {} form must be > 0 ({})", away.name, away.form));
  }

  // Strengths
  auto homeStrength{home.elo + home.homeBonus};
  auto awayStrength{away.elo};

  // Randomness based on form
  if (home.form) {
    std::uniform_real_distribution<double> dist(-home.form, home.form);
    homeStrength += dist(random);
  }
  if (away.form) {
    std::uniform_real_distribution<double> dist(-away.form, away.form);
    awayStrength += dist(random);
  }

  // Second half strength
  if (isSecondHalf) {
    homeStrength += home.secondHalfStrength;
    awayStrength += away.secondHalfStrength;
  }

  // Simulate goals
  const auto difference{homeStrength - awayStrength};
  const auto homeLambda{BASE_GOALS *
                        std::pow(10.0, difference / ELO_DIVISOR)};
  const auto awayLambda{BASE_GOALS *
                        std::pow(10.0, -difference / ELO_DIVISOR)};
  std::poisson_distribution<int> homeDistribution(homeLambda);
  std::poisson_distribution<int> awayDistribution(awayLambda);

  const auto homeGoals{homeDistribution(random)};
  const auto awayGoals{awayDistribution(random)};

  return {.home = game.home,
          .away = game.away,
          .homeGoals = homeGoals,
          .awayGoals = awayGoals};
}

} // namespace football
