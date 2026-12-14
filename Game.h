// Game.h
// Controls the whole match: team selection, toss, innings, scorecard and result.

#ifndef GAME_H
#define GAME_H

#include <string>
#include "Team.h"

class Game {
public:
    Game();

    int playersPerTeam;     // players in each team (4)
    int maxBalls;           // balls in each innings (6)
    int totalPlayers;       // players in the pool (11)
    std::string players[11];

    bool isFirstInnings;
    Team teamA, teamB;
    Team *battingTeam, *bowlingTeam;
    Player *batsman, *bowler;

    // Game flow
    void welcome();
    void showAllPlayers();
    int  takeIntegerInput();
    void selectPlayers();
    bool validateSelectedPlayer(int index);
    void showTeamPlayers();
    void toss();
    void tossChoice(Team tossWinnerTeam);
    void startFirstInnings();
    void initializePlayers();
    void playInnings();
    void bat();
    bool validateInningsScore();
    void showGameScorecard();
    void startSecondInnings();
    void decideWinner();
    void matchSummary();

private:
    bool selected[11];      // which pool players are already picked
    void pause(int milliseconds);
    void waitForEnter(const std::string &message);
};

#endif
