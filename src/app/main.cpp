#include <algorithm>
#include <chrono>
#include <format>
#include <fstream>
#include <iostream>
#include <string_view>
#include <thread>
#include <vector>

#include "app/options.hpp"
#include "input/team_loader.hpp"
#include "league/schedule.hpp"
#include "score/score_model.hpp"
#include "simulation/many_seasons.hpp"
#include "stats/print_results.hpp"

int main(int argc, char *argv[]) {
  const std::vector<std::string_view> args(argv + 1, argv + argc);
  const auto options = football::parseOptions(args);
  if (!options) {
    std::cerr << "Error: " << options.error() << "\n\n" << football::usage();
    return 1;
  }
  if (options->help) {
    std::cout << football::usage();
    return 0;
  }

  const auto teams = football::loadTeams(options->teamsFile);
  if (!teams) {
    std::cerr << "Error: " << teams.error() << '\n';
    return 1;
  }

  for (const auto &team : *teams) {
    if (team.form < 0) {
      std::cerr << std::format("Error: team {} has form {}, must be >= 0\n",
                               team.name, team.form);
      return 1;
    }
  }

  const auto schedule = football::makeSchedule(teams->size());

  const football::ScoreModel model;

  // 0 means all cores, hardware_concurrency() itself returns 0 if unknown
  const auto threads = options->threads == 0
                           ? std::thread::hardware_concurrency()
                           : options->threads;

  // same number playManySeasons uses: at least 1, at most one per season
  const auto threadsUsed =
      std::clamp<std::size_t>(threads, 1, options->seasons);

  const auto start = std::chrono::steady_clock::now();
  const auto stats = football::playManySeasons(
      *teams, schedule, model, options->seasons, options->seed, threadsUsed);
  const std::chrono::duration<double> elapsed =
      std::chrono::steady_clock::now() - start;

  std::cout << std::format("Simulated {} seasons in {:.2f} s on {} {}\n\n",
                           stats.seasons(), elapsed.count(), threadsUsed,
                           threadsUsed == 1 ? "thread" : "threads");

  football::printResults(stats, *teams, std::cout);

  if (options->csvFile) {
    std::ofstream file(*options->csvFile);
    if (!file) {
      std::cerr << "Error: can't write to " << options->csvFile->string()
                << '\n';
      return 1;
    }
    football::writeResultsCsv(stats, *teams, file);
    std::cout << "\nSaved results to " << options->csvFile->string() << '\n';
  }

  return 0;
}
