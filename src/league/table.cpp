#include "league/table.hpp"
#include <algorithm>

namespace football {

LeagueTable::LeagueTable(std::size_t teamCount) : rows_(teamCount) {
  for (TeamId id = 0; id < teamCount; ++id) {
    rows_[id].team = id;
  }
}

void LeagueTable::add(const GameResult &result) {
  // TODO(sylwia): update points, goals, wins, draws, losses

  // get both teams rows after the game
  TableRow &home = rows_[result.home];
  TableRow &away = rows_[result.away];

  // +1 game played for both
  home.gamesPlayed++;
  away.gamesPlayed++;

  // how many goals the team scored
  home.goalsScored += result.homeGoals;
  away.goalsScored += result.awayGoals;

  // how many goals team connceded
  home.goalsConceded += result.awayGoals;
  away.goalsConceded += result.homeGoals;

  // points & wins/loses/draws
  if (result.homeGoals > result.awayGoals) {
    // if home wins - they get +1 win, +3 points and away gets +1 loss
    home.wins++;
    home.points += 3;
    away.losses++;
  }
  else if (result.homeGoals < result.awayGoals) {
    // if away wins - same logic as above but swap team
    away.wins++;
    away.points += 3;
    home.losses++;
  }
  else {
    // draw - both +1 draw and +1 point
    home.draws++;
    away.draws++;
    home.points++;
    away.points++;
  }
}

std::vector<TableRow> LeagueTable::sorted() const {
  // TODO(sylwia): sort by points and after that by the other rules

  // cant sort rows_ directly because of the 'const' method on the bottom of the class
  // and rows_ index must always be equal TeamId - otherwise add() would mess up the points for the teams

  // copy of the rows_ vector
  std::vector<TableRow> result = rows_;

  // sort the copy with ranges lambda
  std::ranges::sort(result, [](const TableRow &a, const TableRow &b){
    // lambda returning true if team a has to be higher in the table than team b

    // 1st option - if there is a difference in points
    if (a.points != b.points) {
      return a.points > b.points;
    }
    // 2nd optin - if same amount of points - check the balance in goals (scored and lost)
    if (a.goalDifference() != b.goalDifference()) {
      return a.goalDifference() > b.goalDifference();
    }

    // 3rd option - if same difference in goals lost and scored - check the scored goals 
    if (a.goalsScored != b.goalsScored) {
      return a.goalsScored > b.goalsScored;
    }

    // 4th option - if all above are equal - return a.team < b.team; so the order is always predictable
    return a.team < b.team; 
  });
  return result;
}

void LeagueTable::reset() {
  // TODO(sylwia): set all rows back to zero

  // reset every attribute loop
  for (TeamId id = 0; id < rows_.size(); ++id) {
    // overwrite the old row with a new empty object
    rows_[id] = TableRow{};
    // instantly give it back its teams ID number
    rows_[id].team = id;
  }
}

} // namespace football
