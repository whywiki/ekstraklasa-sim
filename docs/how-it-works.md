# How it works

## The idea

Before season starts nobody can say for sure where team will finish. Figuring it out with a formula is not practical: 306 games each with many possible scores give an very big number of possible seasons.

So instead the program plays the season many times with random results and counts what happens. If a team finished first in 70,000 of 100,000 seasons, its chance of winning the league is about 70%. This method is called Monte Carlo simulation.

## The data

Each team in `data/teams.csv` has:

- `elo`: its strength rating. The difference between two ratings decides who is likely to win.
- `home_bonus`: extra strength when playing at home.
- `form`: the nonnegative maximum random strength adjustment for a game. It makes a team more unpredictable rather than changing its average strength.
- `second_half_strength`: extra strength applied only in the second half of the season.

The ratings are from [ClubElo](http://clubelo.com), taken on 12 December 2026. The home bonus of 60 is close to the home advantage ClubElo uses for Polish games.

## One game

For each game the program works out each team's strength:

- home: `elo + random form adjustment + home_bonus`
- away: `elo + random form adjustment`

Here, `form` is a random adjustment between `-form` and `form`, so it affects how unpredictable the team's strength is. Starting with the first game in the second half of the season, each team's `second_half_strength` is also added. From the difference between the two strengths it gets the average number of goals each team scores in the game:

```text
home = 1.35 × 10^(difference / 800)
away = 1.35 × 10^(-difference / 800)
```

The actual goals are then guessed at random from a Poisson distribution with that average. The average says what happens over many games: a single game can still end with more goals, fewer, or none.

Two examples per full game:

| Game                                    | Home goals | Away goals |
| --------------------------------------- | ---------: | ---------: |
| Two equal teams, home bonus 60          |        1.6 |        1.1 |
| Lech (1672) at home vs Wieczysta (1435) |        3.2 |        0.6 |

Over many games this gives about 2.8 goals per game with the home team winning about 48% of games 23% draws and 29% away wins.

## One season

Every team plays every other team twice, once at home and once away: 306 games for 18 teams. A win gives 3 points, draw 1 and loss 0. At the end the table is sorted by points then goal difference then goals scored.

## Many seasons

The program plays 100,000 seasons and after each one notes which position every team finished. At the end it divides those counts by the number of seasons which gives the chances in the table. The relegation chance is the chance of finishing in the last three places and the average position is the mean of all final positions.

The seasons are split across all CPU cores. Each thread keeps its own counts and they are added together at the end so threads never write to the same data. Each season gets its own random generator built from the seed and the season number. Because of that the same seed always gives the same result whether it runs on one thread or sixteen.

## Limitations

- Ratings stay the same for the whole season. Real teams get stronger or weaker as the season goes on.
- `second_half_strength` is applied only after the season reaches its halfway point.
- All games are in round 1. Nothing uses rounds yet so the results are not affected.
- When two teams are level on points goal difference and goals scored the one listed first in the file finishes higher.
- Draws come out a bit less often than in real football which is common for this kind of model.
