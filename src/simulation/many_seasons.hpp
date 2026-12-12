#pragma once

#include <cstddef>
#include <cstdint>
#include <span>

#include "core/team.hpp"
#include "league/schedule.hpp"
#include "score/score_model.hpp"
#include "stats/position_stats.hpp"

namespace football {

// plays many seasons and counts where each team finished.
// The seasons are split between threads. The same seed always gives
// the same result, no matter how many threads are used
[[nodiscard]] PositionStats
playManySeasons(std::span<const Team> teams, const Schedule &schedule,
                const ScoreModel &model, std::size_t seasons,
                std::uint64_t seed, std::size_t threadCount = 1);

} // namespace football
