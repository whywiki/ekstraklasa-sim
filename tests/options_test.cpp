#include <gtest/gtest.h>

#include <string_view>
#include <vector>

#include "app/options.hpp"

namespace {

using football::parseOptions;

// parses the given arguments, as if typed after the program name
auto parse(std::vector<std::string_view> args) { return parseOptions(args); }

} // namespace

TEST(Options, DefaultsWhenNothingGiven) {
  const auto options = parse({});
  ASSERT_TRUE(options);
  EXPECT_EQ(options->teamsFile, "data/teams.csv");
  EXPECT_EQ(options->seasons, 100'000u);
  EXPECT_EQ(options->seed, 58u);
  EXPECT_EQ(options->threads, 0u);
  EXPECT_FALSE(options->csvFile);
  EXPECT_FALSE(options->help);
}

TEST(Options, ReadsAllOptions) {
  const auto options = parse(
      {"my_teams.csv", "--seasons", "1000", "--seed", "7", "--threads", "4"});
  ASSERT_TRUE(options);
  EXPECT_EQ(options->teamsFile, "my_teams.csv");
  EXPECT_EQ(options->seasons, 1000u);
  EXPECT_EQ(options->seed, 7u);
  EXPECT_EQ(options->threads, 4u);
}

TEST(Options, FileCanComeAfterOptions) {
  const auto options = parse({"--seasons", "10", "my_teams.csv"});
  ASSERT_TRUE(options);
  EXPECT_EQ(options->teamsFile, "my_teams.csv");
  EXPECT_EQ(options->seasons, 10u);
}

TEST(Options, ReadsCsvFile) {
  const auto options = parse({"--csv", "results.csv"});
  ASSERT_TRUE(options);
  ASSERT_TRUE(options->csvFile);
  EXPECT_EQ(*options->csvFile, "results.csv");
}

TEST(Options, ReadsHelp) {
  const auto options = parse({"--help"});
  ASSERT_TRUE(options);
  EXPECT_TRUE(options->help);
}

TEST(Options, RejectsBadInput) {
  EXPECT_FALSE(parse({"--seasons"}));          // no value
  EXPECT_FALSE(parse({"--seasons", "abc"}));   // not a number
  EXPECT_FALSE(parse({"--seasons", "10x"}));   // junk after number
  EXPECT_FALSE(parse({"--seasons", "-5"}));    // negative
  EXPECT_FALSE(parse({"--seasons", "0"}));     // zero seasons
  EXPECT_FALSE(parse({"--colour", "red"}));    // unknown option
  EXPECT_FALSE(parse({"--csv"}));              // no file name
  EXPECT_FALSE(parse({"one.csv", "two.csv"})); // two files
}
