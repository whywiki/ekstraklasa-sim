<div align="center">

# Ekstraklasa Simulator

[![C++](https://img.shields.io/badge/C++-23-00599C?style=for-the-badge&labelColor=2D2D2D&logo=cplusplus&logoColor=white)](https://isocpp.org)
&nbsp;&nbsp;
[![CMake](https://img.shields.io/badge/CMake-3.20+-064F8C?style=for-the-badge&labelColor=2D2D2D&logo=cmake&logoColor=white)](https://cmake.org)
&nbsp;&nbsp;
[![GoogleTest](https://img.shields.io/badge/GoogleTest-1.17-34A853?style=for-the-badge&labelColor=2D2D2D&logo=google&logoColor=white)](https://github.com/google/googletest)
&nbsp;&nbsp;
[![CI](https://img.shields.io/github/actions/workflow/status/whywiki/ekstraklasa-sim/ci.yml?branch=main&style=for-the-badge&labelColor=2D2D2D&logo=githubactions&logoColor=white&label=CI)](https://github.com/whywiki/ekstraklasa-sim/actions)

Simulates the Polish top football league (Ekstraklasa) 100,000 times and shows how likely each team is to finish in every position. Written in modern C++23.

<br>

<img src="docs/results-heatmap.png" alt="Chance of each Ekstraklasa team finishing in each position" width="100%">

</div>

<br>

Each row is a team, each column is a final position, and each cell the chance in percent of finishing at each position.

## How it works

1. Read the teams and their ratings from `data/teams.csv`.
2. Build the season: every team plays every other team twice - once at home and once away.
3. Give each game a random score. Stronger teams score more on average but upsets still happen.
4. Add up the points and sort the final table.
5. Repeat 100,000 times and count where each team finished.

Each game is played as two halves. The goals in each half are drawn from a Poisson distribution whose average depends on the rating gap between the teams.

More detail in [docs/how-it-works.md](docs/how-it-works.md).

## Does it work?

We ran the simulator on last season using only the ratings from 17 July 2025 (day before it started) and compared the prediction with the real [final table](https://en.wikipedia.org/wiki/2025%E2%80%9326_Ekstraklasa).

<div align="center">
<img src="docs/test-2025.png" alt="Predicted vs actual final position, Ekstraklasa 2025/26" width="80%">
</div>

<br>

Three of the top four and two of the three relegated teams were predicted correctly and teams finished on average three places from where the model expected. However model is too confident: Górnik in 2nd and Wisła Płock in 8th surprised our model.

To run the same test: `./build/simulator data/teams-2025-26.csv`

## Usage

### Build

Needs CMake 3.20+ and a C++23 compiler (GCC 13+, Clang 17+).

```bash
cmake -S . -B build
cmake --build build
```

### Test

```bash
ctest --test-dir build
```

### Run

Run it from the repository root.

```bash
./build/simulator
./build/simulator --seasons 1000 --csv results.csv
```

| Option        | Default          | Meaning                       |
| ------------- | ---------------- | ----------------------------- |
| `teams.csv`   | `data/teams.csv` | file with the teams           |
| `--seasons N` | 100000           | number of seasons to play     |
| `--seed N`    | 58               | starting point for randomness |
| `--threads N` | all cores        | number of threads             |
| `--csv FILE`  | none             | also save the results as CSV  |

## Data

```text
name,elo,home_bonus,form,second_half_strength
Lech Poznan,1672,60,0,0
```

Ratings come from [ClubElo](http://clubelo.com) taken on 12 December 2026.

<br>

Made by Wiktor (simulation, statistics and output), Sylwia (team input and league table) and Oliver (score model).
