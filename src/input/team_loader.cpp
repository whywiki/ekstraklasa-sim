#include "input/team_loader.hpp"
#include <fstream>
#include <sstream>
#include <string>

namespace football {

  std::expected<std::vector<Team>, std::string>
  loadTeams(const std::filesystem::path &path) {
    // TODO(sylwia): read the CSV file

    // open file
    std::ifstream file(path);
    if (!file.is_open()) {
        return std::unexpected("cannot open file: " + path.string());
    }

    // skip the 1st line (header)
    std::string line;
    if (!std::getline(file, line)) {
        return std::unexpected("empty file");
    }

    // line by line team reader
    std::vector<Team> teams;
    while (std::getline(file, line)) {
      // if the line is empty - skip
      if (line.empty()) {
        continue;
      }

      // line turned into a stream
      std::stringstream ss(line);
      std::string name, eloStr, homeBonusStr, formStr, secondHalfStr;

      // separatnig the stream into 5 attributes (separated by ',') 
      std::getline(ss, name, ',');
      std::getline(ss, eloStr, ',');
      std::getline(ss, homeBonusStr, ',');
      std::getline(ss, formStr, ',');
      std::getline(ss, secondHalfStr); // last element has no ',' at the end

      // if one of the attributes is empty - return unexpected
      if (name.empty() || eloStr.empty() || homeBonusStr.empty() || formStr.empty() || secondHalfStr.empty()) {
        return std::unexpected("invalid CSV row: " + line);
      }
      
      // make the Team object
      Team team;
      team.id = teams.size(); // 0 for 1st team, 1 for 2nd...
      team.name = name;
          // turn strings to double as the class needs
      team.elo = std::stod(eloStr);
      team.homeBonus = std::stod(homeBonusStr);
      team.form = std::stod(formStr);
      team.secondHalfStrength = std::stod(secondHalfStr);

      teams.push_back(team);
    }

    return teams;
  }
} // namespace football
