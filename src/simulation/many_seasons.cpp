#include "simulation/many_seasons.hpp"

#include <algorithm>
#include <random>
#include <thread>
#include <vector>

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
                              std::size_t seasons, std::uint64_t seed,
                              std::size_t threadCount) {
  // at least 1 thread, and no more threads than seasons
  threadCount = std::clamp<std::size_t>(threadCount, 1,
                                        std::max<std::size_t>(seasons, 1));

  // each thread counts its own seasons, so threads never share data
  std::vector<PositionStats> results(threadCount, PositionStats(teams.size()));
  {
    std::vector<std::jthread> threads;
    for (std::size_t thread = 0; thread < threadCount; ++thread) {
      threads.emplace_back([&, thread] {
        // thread 0 plays seasons 0, 4, 8, ...; thread 1 plays 1, 5, 9, ...
        for (auto season = thread; season < seasons; season += threadCount) {
          auto random = generatorForSeason(seed, season);
          results[thread].add(playSeason(teams, schedule, model, random));
        }
      });
    }
  } // jthreads wait for each other to finish here

  PositionStats total(teams.size());
  for (const auto &result : results) {
    total.merge(result);
  }
  return total;
}

} // namespace football
