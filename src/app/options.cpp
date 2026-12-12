#include "app/options.hpp"

#include <charconv>
#include <format>
#include <system_error>

namespace football {

namespace {

// reads a whole number from text, for example "1000"
template <typename Number>
std::expected<Number, std::string> parseNumber(std::string_view option,
                                               std::string_view text) {
  Number value{};
  const auto [end, error] =
      std::from_chars(text.data(), text.data() + text.size(), value);
  if (error != std::errc{} || end != text.data() + text.size()) {
    return std::unexpected(
        std::format("{} needs a whole number, got '{}'", option, text));
  }
  return value;
}

} // namespace

std::expected<Options, std::string>
parseOptions(std::span<const std::string_view> args) {
  Options options;
  bool fileGiven{false};

  for (std::size_t i = 0; i < args.size(); ++i) {
    const auto arg = args[i];

    if (arg == "--help" || arg == "-h") {
      options.help = true;
      continue;
    }

    if (arg.starts_with("--")) {
      // every other option needs a value after it
      if (i + 1 >= args.size()) {
        return std::unexpected(std::format("{} needs a value", arg));
      }
      const auto value = args[++i];

      if (arg == "--seasons") {
        const auto seasons = parseNumber<std::size_t>(arg, value);
        if (!seasons) {
          return std::unexpected(seasons.error());
        }
        if (*seasons == 0) {
          return std::unexpected("--seasons must be at least 1");
        }
        options.seasons = *seasons;
      } else if (arg == "--seed") {
        const auto seed = parseNumber<std::uint64_t>(arg, value);
        if (!seed) {
          return std::unexpected(seed.error());
        }
        options.seed = *seed;
      } else if (arg == "--threads") {
        const auto threads = parseNumber<std::size_t>(arg, value);
        if (!threads) {
          return std::unexpected(threads.error());
        }
        options.threads = *threads;
      } else if (arg == "--csv") {
        options.csvFile = value;
      } else {
        return std::unexpected(std::format("unknown option {}", arg));
      }
      continue;
    }

    // anything else is the teams file
    if (fileGiven) {
      return std::unexpected(std::format("unexpected argument '{}'", arg));
    }
    options.teamsFile = arg;
    fileGiven = true;
  }

  return options;
}

std::string usage() {
  return "Usage: simulator [teams.csv] [options]\n"
         "\n"
         "Options:\n"
         "  --seasons N   how many seasons to play (default 100000)\n"
         "  --seed N      starting number for random results (default 58)\n"
         "  --threads N   how many threads to use (default 0 = all cores)\n"
         "  --csv FILE    also save the results to a CSV file\n"
         "  --help        show this text\n";
}

} // namespace football
