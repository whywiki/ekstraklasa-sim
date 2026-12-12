#pragma once

#include <cstddef>
#include <ostream>
#include <span>

#include "core/team.hpp"
#include "stats/position_stats.hpp"

namespace football {

// prints a table: one row per team, one column per final position,
// and the chance of relegation at the end
void printResults(const PositionStats &stats, std::span<const Team> teams,
                  std::ostream &out, std::size_t relegatedTeams = 3);

} // namespace football
