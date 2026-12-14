# CRIC-IN: Virtual Cricket Game in C++

A console-based cricket game built with C++ and Object-Oriented Programming.
This is my project from the vocational training **"Programming in C and C++ with AI"** at Internshala Trainings (2026).

## Features

- A pool of 11 players. Team-A and Team-B pick 4 players each, taking turns.
- Input checks: letters, numbers out of range and players already picked are rejected.
- A random toss. The winner chooses to bat or bowl.
- Two innings of 6 balls each. Every ball scores 0 to 6 runs at random, and **0 means OUT**.
- A live scorecard after every ball.
- The result: won by runs, won by wickets, or a tie.
- A full match summary with batting and bowling figures for every player.

## Project structure

| File | What it contains |
| --- | --- |
| `Player.h` | `Player` class: name, runs, balls faced, balls bowled, runs given, wickets |
| `Team.h` | `Team` class: name, players (`vector<Player>`), total runs, wickets lost, balls bowled |
| `Game.h` | `Game` class declaration: the whole match flow |
| `Game.cpp` | Definitions of all `Player`, `Team` and `Game` functions |
| `main.cpp` | Starts the game and calls each step in order |
| `CricketGame_single_file.cpp` | The same program in one file, for online compilers |
| `sample_run.txt` | Output of a full sample match |

## OOP concepts used

- Classes and objects (`Player`, `Team`, `Game`)
- Encapsulation and constructors
- Pointers to objects (current batting/bowling team, batsman and bowler)
- STL `vector`
- Random numbers with `rand()` and `srand(time(NULL))`
- Modular code with header (`.h`) and source (`.cpp`) files

## How to run

**Command line (GCC / MinGW):**

```bash
g++ -std=c++11 main.cpp Game.cpp -o CricketGame
./CricketGame        # on Windows: CricketGame.exe
```

**Code::Blocks / Dev-C++:** create a new console project, add all `.h` and `.cpp` files except `CricketGame_single_file.cpp`, turn on C++11, then build and run.

**Online:** paste `CricketGame_single_file.cpp` into an online C++ compiler such as onlinegdb.com and run it.

## Sample output

See [`sample_run.txt`](sample_run.txt) for the output of a full match: team selection, toss, ball-by-ball scorecard, result and match summary.

## Future scope

- Overs, multiple bowlers and extras (wides, no-balls)
- A graphical version using Qt or SFML
- Saving match history to files
- A computer opponent that picks its own team
