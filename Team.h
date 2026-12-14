// Team.h
// Stores a team's name, its players and its innings totals.

#ifndef TEAM_H
#define TEAM_H

#include <string>
#include <vector>
#include "Player.h"

class Team {
public:
    Team();

    std::string name;
    int totalRunsScored;
    int wicketsLost;
    int totalBallsBowled;

    std::vector<Player> players;
};

#endif
