// Player.h
// Stores the details and match statistics of a single player.

#ifndef PLAYER_H
#define PLAYER_H

#include <string>

class Player {
public:
    Player();

    std::string name;
    int id;

    // Batting statistics
    int runsScored;
    int ballsPlayed;

    // Bowling statistics
    int ballsBowled;
    int runsGiven;
    int wicketsTaken;
};

#endif
