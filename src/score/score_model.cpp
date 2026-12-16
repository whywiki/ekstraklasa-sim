#include "score/score_model.hpp"

#include <stdexcept>

namespace football {

GameResult ScoreModel::play(const Game &game,
                            [[maybe_unused]] std::span<const Team> teams,
                            [[maybe_unused]] RandomGenerator &random) const {

  constexpr auto BASE_GOALS_PER_HALF{0.675};
  constexpr auto ELO_DIVISOR{800.0};

  // Find teams
  const auto homeIt{std::ranges::find(teams, game.home, &Team::id)};
  const auto awayIt{std::ranges::find(teams, game.away, &Team::id)};

  if (homeIt == teams.end() || awayIt == teams.end()) {
    throw std::runtime_error("Game references an unknown team");
  }

  const auto &home{*homeIt};
  const auto &away{*awayIt};

  // First-half strengths
  const auto homeStrength{home.elo + home.form + home.homeBonus};
  const auto awayStrength{away.elo + away.form};

  // Second-half strengths
  const auto homeSecondHalf{homeStrength + home.secondHalfStrength};
  const auto awaySecondHalf{awayStrength + away.secondHalfStrength};

  // Simulate goals
  int homeGoals{};
  int awayGoals{};

  for (const auto &[homeS, awayS] :
       {std::pair{homeStrength, awayStrength},
        std::pair{homeSecondHalf, awaySecondHalf}}) {

    const auto difference{homeS - awayS};
    const auto homeLambda{BASE_GOALS_PER_HALF *
                          std::pow(10.0, difference / ELO_DIVISOR)};
    const auto awayLambda{BASE_GOALS_PER_HALF *
                          std::pow(10.0, -difference / ELO_DIVISOR)};

    std::poisson_distribution<int> homeDistribution(homeLambda);
    std::poisson_distribution<int> awayDistribution(awayLambda);

    homeGoals += homeDistribution(random);
    awayGoals += awayDistribution(random);
  }

  return {.home = game.home,
          .away = game.away,
          .homeGoals = homeGoals,
          .awayGoals = awayGoals};
}

} // namespace football
