#pragma once

#include <cstddef>
#include <span>
#include <vector>

#include "core/types.hpp"
#include "league/table.hpp"

namespace football {

// counts how often each team finished in each position
class PositionStats {
public:
  explicit PositionStats(std::size_t teamCount);

  // adds one final table (best team first)
  void add(std::span<const TableRow> finalTable);

  // adds counts from another object (used to join results from threads)
  void merge(const PositionStats &other);

  // chance (0 to 1) that a team finishes in a position. Position starts at 0
  [[nodiscard]] double probability(TeamId team, std::size_t position) const;

  // chance (0 to 1) that a team finishes in one of the last places
  [[nodiscard]] double relegationChance(TeamId team,
                                        std::size_t relegatedTeams = 3) const;

  // average final position of a team, starting at 1 (1.0 = always first)
  [[nodiscard]] double averagePosition(TeamId team) const;

  [[nodiscard]] std::size_t teamCount() const { return teamCount_; }
  [[nodiscard]] std::size_t seasons() const { return seasons_; }

private:
  // where a team and position are stored in counts_
  [[nodiscard]] std::size_t index(TeamId team, std::size_t position) const {
    return team * teamCount_ + position;
  }

  std::size_t teamCount_ = 0;
  std::size_t seasons_ = 0;
  std::vector<std::size_t> counts_; // teamCount x teamCount, row = team
};

} // namespace football
