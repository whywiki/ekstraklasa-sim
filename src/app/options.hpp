#pragma once

#include <cstddef>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace football {

// settings the user can change when running the program
struct Options {
  std::filesystem::path teamsFile{"data/teams.csv"};
  std::size_t seasons{100'000};
  std::uint64_t seed{58};
  std::size_t threads{0};                       // 0 = use all CPU cores
  std::optional<std::filesystem::path> csvFile; // empty = no CSV file
  bool help{false};
};

// reads options from the command line (without the program name).
// Returns an error message if something is wrong
[[nodiscard]] std::expected<Options, std::string>
parseOptions(std::span<const std::string_view> args);

// text shown for --help
[[nodiscard]] std::string usage();

} // namespace football
