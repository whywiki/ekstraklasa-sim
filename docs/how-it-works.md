# How it works

## The idea

Before season starts nobody can say for sure where team will finish. Figuring it out with a formula is not practical: 306 games each with many possible scores give an very big number of possible seasons.

So instead the program plays the season many times with random results and counts what happens. If a team finished first in 70,000 of 100,000 seasons, its chance of winning the league is about 70%. This method is called Monte Carlo simulation.

## The data

Each team in `data/teams.csv` has:

- `elo`: its strength rating. The difference between two ratings decides who is likely to win.
- `home_bonus`: extra strength when playing at home.
- `form` and `second_half_strength`: extra adjustments 0 for every team at the moment.

The ratings are from [ClubElo](http://clubelo.com), taken on 12 December 2026. The home bonus of 60 is close to the home advantage ClubElo uses for Polish games.

## One game

Game is played as two halves. For each half the program works out each team strength:

- home: `elo + form + home_bonus`
- away: `elo + form`

In the second half, each team's `second_half_strength` is added. From the difference between the two strengths it gets the average number of goals each team scores in that half:

```text
home = 0.675 × 10^(difference / 800)
away = 0.675 × 10^(-difference / 800)
```

The actual goals are then guessed at random from a Poisson distribution with that average. The average says what happens over many games: a single half can still end with more goals, fewer, or none.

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
- `form` is a fixed number so it works exactly like a change to `elo`.
- `second_half_strength` applies to the second half of every game not the second half of the season.
- All games are in round 1. Nothing uses rounds yet so the results are not affected.
- When two teams are level on points goal difference and goals scored the one listed first in the file finishes higher.
- Draws come out a bit less often than in real football which is common for this kind of model.
