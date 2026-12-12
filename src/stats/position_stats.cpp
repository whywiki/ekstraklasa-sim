#include "stats/position_stats.hpp"

#include <stdexcept>

namespace football {

PositionStats::PositionStats(std::size_t teamCount)
    : teamCount_(teamCount), counts_(teamCount * teamCount, 0) {}

void PositionStats::add(std::span<const TableRow> finalTable) {
  if (finalTable.size() != teamCount_) {
    throw std::invalid_argument("Final table has the wrong number of teams");
  }

  for (std::size_t position = 0; position < finalTable.size(); ++position) {
    ++counts_.at(index(finalTable[position].team, position));
  }
  ++seasons_;
}

void PositionStats::merge([[maybe_unused]] const PositionStats &other) {
  // TODO(wiki): add the other counts to ours
}

double PositionStats::probability(TeamId team, std::size_t position) const {
  if (seasons_ == 0) {
    return 0.0;
  }
  return static_cast<double>(counts_.at(index(team, position))) /
         static_cast<double>(seasons_);
}

} // namespace football
