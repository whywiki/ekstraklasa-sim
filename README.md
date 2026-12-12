# Ekstraklasa Sim

A C++ project that simulates full season of the Polish (we could still pick something else if you feel like it) football league (Ekstraklasa) many times with random results.

Each team has a strength rating. Stronger teams win more often, but not always. After many simulated seasons the program shows how likely each team is to finish in each place in the table and how likely it is to drop out of the league.

## Score calculation

The simulator calculates goals separately for each half and adds them together for the final score. For the first half, team strengths are:

- Home: `elo + form + homeBonus`
- Away: `elo + form`

For the second half, each team's `secondHalfStrength` is added to its first-half strength. The home bonus is included in the home team's strength in both halves.

For each half, the simulator compares the two strengths. If `difference` is the home team's strength minus the away team's strength, it calculates each team's lambda (expected goals for that half):

```text
home lambda = 0.675 × 10^(difference / 800)
away lambda = 0.675 × 10^(-difference / 800)
```

It then samples each team's goals from a Poisson distribution using that team's lambda. Lambda is an average, not a fixed score: for example, a lambda of 0.675 means an average of 0.675 goals per half over many simulations, while an individual half can have more or fewer goals. A strength advantage raises one team's expected goals and lowers the other's, but the random scores still allow draws and upsets.

### Parameter ranges

| Parameter            | Suggested range | Notes                                                                                                                                                                                                |
| -------------------- | --------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `elo`                | 1,300–1,700     | A useful starting range for a league with an average near 1,500. Only differences between teams affect the score calculation, so the absolute ratings can use another scale if applied consistently. |
| `homeBonus`          | 50–100          | A positive home advantage. It is included in the home team's strength in both halves.                                                                                                                |
| `form`               | -100 to +100    | A modest short-term adjustment; use 0 when no form data is available.                                                                                                                                |
| `secondHalfStrength` | -50 to +50      | A modest adjustment specific to the second half; use 0 when there is no evidence for a difference.                                                                                                   |

With the current formula, an 800-point strength difference multiplies the stronger side's expected goals by 10 and divides the weaker side's by 10, so very large gaps produce extreme score expectations. Tune these values against real results if suitable data becomes available.

## Build

```bash
cmake -S . -B build
cmake --build build
```

## Run

```bash
./build/simulator
```

Options:

```bash
./build/simulator [teams.csv] [--seasons N] [--seed N] [--threads N] [--csv FILE]
./build/simulator --help
```

By default it reads `data/teams.csv`, plays 100000 seasons with seed 58 and uses all CPU cores.
`--csv results.csv` also saves the results to a csv file.

## Test

```bash
ctest --test-dir build --output-on-failure
```

## Team

| Person | Part                                                                      | Folders                                  |
| ------ | ------------------------------------------------------------------------- | ---------------------------------------- |
| sylwia | Read teams, build the schedule, league table                              | `src/input`, `src/league`                |
| oliver | Decide game scores from team strength, real team data in `data/teams.csv` | `src/score`, `data`                      |
| wiki   | Play seasons, count results, print output, CI                             | `src/simulation`, `src/stats`, `src/app` |

Everyone writes tests for their own part in `tests/`.

Search the code for `TODO(sylwia)`, `TODO(oliver)` or `TODO(wiki)` to find your tasks.

## Workflow

You can't push to `main` directly. Every change goes through a pull request:

1. Make a branch from `main`:
   ```bash
   git checkout main && git pull
   git checkout -b feat/your-task
   ```
2. Commit and push your work:
   ```bash
   git push -u origin feat/your-task
   ```
3. Open a pull request on GitHub.
4. Wait for the tests to pass (green tick). A PR with failing tests can't be merged.
5. Merge with **Squash and merge** (this is the only option I enabled either way)
