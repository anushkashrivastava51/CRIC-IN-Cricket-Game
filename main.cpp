// main.cpp
// CRIC-IN: a virtual cricket game built with C++ and OOP.
// Compile: g++ main.cpp Game.cpp -o CricketGame
// Run:     ./CricketGame   (Windows: CricketGame.exe)

#include <cstdlib>
#include <ctime>
#include "Game.h"

int main() {
    srand(time(NULL));          // different random results every match

    Game game;

    game.welcome();             // banner and instructions
    game.showAllPlayers();      // pool of 11 players
    game.selectPlayers();       // build Team-A and Team-B
    game.showTeamPlayers();     // show both teams
    game.toss();                // toss and choice of play
    game.startFirstInnings();   // first innings (6 balls)
    game.startSecondInnings();  // second innings (chase)
    game.decideWinner();        // result
    game.matchSummary();        // full scorecard

    return 0;
}
