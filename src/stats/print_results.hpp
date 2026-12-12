#pragma once

#include <cstddef>
#include <ostream>
#include <span>

#include "core/team.hpp"
#include "stats/position_stats.hpp"

namespace football {

// prints a table: one row per team, one column per final position,
// the chance of relegation and the average position.
// Teams are sorted by average position, best first
void printResults(const PositionStats &stats, std::span<const Team> teams,
                  std::ostream &out, std::size_t relegatedTeams = 3);

// writes the same results as CSV, with chances from 0 to 1.
void writeResultsCsv(const PositionStats &stats, std::span<const Team> teams,
                     std::ostream &out, std::size_t relegatedTeams = 3);

} // namespace football
