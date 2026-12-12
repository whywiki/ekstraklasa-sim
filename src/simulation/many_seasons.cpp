#include "simulation/many_seasons.hpp"

#include "simulation/season.hpp"

namespace football {

PositionStats playManySeasons(std::span<const Team> teams,
                              const Schedule &schedule, const ScoreModel &model,
                              std::size_t seasons, std::uint64_t seed) {
  // TODO(wiki): later split the seasons across several threads
  RandomGenerator random(seed);
  PositionStats stats(teams.size());

  for (std::size_t season = 0; season < seasons; ++season) {
    stats.add(playSeason(teams, schedule, model, random));
  }
  return stats;
}

} // namespace football
