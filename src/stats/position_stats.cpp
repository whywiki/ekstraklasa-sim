#include "stats/position_stats.hpp"

#include <algorithm>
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

void PositionStats::merge(const PositionStats &other) {
  if (other.teamCount_ != teamCount_) {
    throw std::invalid_argument(
        "Can't merge stats with a different team count");
  }

  for (std::size_t i = 0; i < counts_.size(); ++i) {
    counts_[i] += other.counts_[i];
  }
  seasons_ += other.seasons_;
}

double PositionStats::probability(TeamId team, std::size_t position) const {
  if (seasons_ == 0) {
    return 0.0;
  }
  return static_cast<double>(counts_.at(index(team, position))) /
         static_cast<double>(seasons_);
}

double PositionStats::relegationChance(TeamId team,
                                       std::size_t relegatedTeams) const {
  const auto lastPlaces{std::min(relegatedTeams, teamCount_)};

  double chance{0.0};
  for (auto position = teamCount_ - lastPlaces; position < teamCount_;
       ++position) {
    chance += probability(team, position);
  }
  return chance;
}

double PositionStats::averagePosition(TeamId team) const {
  double average{0.0};
  for (std::size_t position = 0; position < teamCount_; ++position) {
    average += static_cast<double>(position + 1) * probability(team, position);
  }
  return average;
}

} // namespace football
