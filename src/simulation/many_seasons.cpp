#include "simulation/many_seasons.hpp"

#include <random>

#include "simulation/season.hpp"

namespace football {

namespace {

// each season gets its own random generator, made from the seed and the
// season number. So a season gives the same result on any thread
RandomGenerator generatorForSeason(std::uint64_t seed, std::size_t season) {
  std::seed_seq sequence{seed, static_cast<std::uint64_t>(season)};
  return RandomGenerator(sequence);
}

} // namespace

PositionStats playManySeasons(std::span<const Team> teams,
                              const Schedule &schedule, const ScoreModel &model,
                              std::size_t seasons, std::uint64_t seed) {
  // TODO(wiki): later split the seasons across several threads
  PositionStats stats(teams.size());

  for (std::size_t season = 0; season < seasons; ++season) {
    auto random = generatorForSeason(seed, season);
    stats.add(playSeason(teams, schedule, model, random));
  }
  return stats;
}

} // namespace football
