// CricketGame.cpp  -  CRIC-IN Virtual Cricket Game (single-file version)
// Classes: Player, Team, Game
// Compile: g++ -std=c++11 CricketGame.cpp -o CricketGame

#include <string>
#include <vector>
// Player.h
// Stores the details and match statistics of a single player.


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

// Team.h
// Stores a team's name, its players and its innings totals.


#include <string>
#include <vector>

class Team {
public:
    Team();

    std::string name;
    int totalRunsScored;
    int wicketsLost;
    int totalBallsBowled;

    std::vector<Player> players;
};

// Game.h
// Controls the whole match: team selection, toss, innings, scorecard and result.


#include <string>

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

// Game.cpp
// Definitions of the Player, Team and Game member functions.

#include <iostream>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <ctime>
#ifdef _WIN32
#include <windows.h>   // Sleep()
#else
#include <unistd.h>    // usleep()
#endif

using namespace std;

// ---------------- Player and Team ----------------

Player::Player() {
    name = "";
    id = -1;
    runsScored = 0;
    ballsPlayed = 0;
    ballsBowled = 0;
    runsGiven = 0;
    wicketsTaken = 0;
}

Team::Team() {
    name = "";
    totalRunsScored = 0;
    wicketsLost = 0;
    totalBallsBowled = 0;
}

// ---------------- Game ----------------

Game::Game() {
    playersPerTeam = 4;
    maxBalls = 6;
    totalPlayers = 11;

    players[0]  = "Virat";
    players[1]  = "Rohit";
    players[2]  = "Dhoni";
    players[3]  = "Hardik";
    players[4]  = "Jadeja";
    players[5]  = "Bumrah";
    players[6]  = "Shami";
    players[7]  = "Gill";
    players[8]  = "Rahul";
    players[9]  = "Pant";
    players[10] = "Siraj";

    for (int i = 0; i < totalPlayers; i++) selected[i] = false;

    isFirstInnings = false;
    teamA.name = "Team-A";
    teamB.name = "Team-B";
    battingTeam = bowlingTeam = NULL;
    batsman = bowler = NULL;
}

void Game::pause(int milliseconds) {
#ifdef _WIN32
    Sleep(milliseconds);
#else
    usleep(milliseconds * 1000);
#endif
}

void Game::waitForEnter(const string &message) {
    cout << message;
    string dummy;
    getline(cin, dummy);
}

void Game::welcome() {
    cout << "\n\t\t---------------------------------------\n";
    cout << "\t\t|============== CRIC-IN ==============|\n";
    cout << "\t\t|                                     |\n";
    cout << "\t\t|   Welcome to the Virtual Cricket    |\n";
    cout << "\t\t|                Game                 |\n";
    cout << "\t\t---------------------------------------\n\n";

    cout << "\t\t----------------------------------------------------------\n";
    cout << "\t\t|====================== INSTRUCTIONS ====================|\n";
    cout << "\t\t|                                                        |\n";
    cout << "\t\t| 1. Create 2 teams (Team-A and Team-B with 4 players    |\n";
    cout << "\t\t|    each) from a given pool of 11 players.              |\n";
    cout << "\t\t| 2. Lead the toss and decide the choice of play.        |\n";
    cout << "\t\t| 3. Each innings will be of 6 balls.                    |\n";
    cout << "\t\t| 4. On each ball the batsman scores 0 to 6 runs at      |\n";
    cout << "\t\t|    random. A score of 0 means the batsman is OUT.      |\n";
    cout << "\t\t----------------------------------------------------------\n\n";
}

void Game::showAllPlayers() {
    waitForEnter("Press Enter to view the pool of players");
    cout << "\n\t\t-----------------------------------\n";
    cout << "\t\t|======== Pool of Players ========|\n";
    cout << "\t\t-----------------------------------\n";
    for (int i = 0; i < totalPlayers; i++) {
        cout << "\t\t\t[" << i << "] " << players[i] << endl;
    }
    cout << endl;
}

int Game::takeIntegerInput() {
    string line;
    while (true) {
        if (!getline(cin, line)) {
            cout << "\nInput ended. Exiting the game.\n";
            exit(0);
        }
        try {
            size_t used;
            int value = stoi(line, &used);
            if (used == line.size()) return value;
        } catch (...) {}
        cout << "Invalid input! Please enter a valid number: ";
    }
}

bool Game::validateSelectedPlayer(int index) {
    if (index < 0 || index >= totalPlayers) {
        cout << "\nPlease select a player number from 0 to " << totalPlayers - 1 << ".\n";
        return false;
    }
    if (selected[index]) {
        cout << "\n" << players[index] << " is already in a team. Please select another player.\n";
        return false;
    }
    return true;
}

void Game::selectPlayers() {
    cout << "-------------------------------------------\n";
    cout << "|====== Create Team-A and Team-B =========|\n";
    cout << "-------------------------------------------\n";

    for (int i = 0; i < playersPerTeam; i++) {
        // Team A picks
        int index;
        do {
            cout << "\nSelect player " << i + 1 << " of Team-A (0-" << totalPlayers - 1 << "): ";
            index = takeIntegerInput();
        } while (!validateSelectedPlayer(index));

        Player playerA;
        playerA.id = index;
        playerA.name = players[index];
        teamA.players.push_back(playerA);
        selected[index] = true;

        // Team B picks
        do {
            cout << "Select player " << i + 1 << " of Team-B (0-" << totalPlayers - 1 << "): ";
            index = takeIntegerInput();
        } while (!validateSelectedPlayer(index));

        Player playerB;
        playerB.id = index;
        playerB.name = players[index];
        teamB.players.push_back(playerB);
        selected[index] = true;
    }
}

void Game::showTeamPlayers() {
    cout << "\n--------------------------\t\t--------------------------\n";
    cout << "|======== Team-A ========|\t\t|======== Team-B ========|\n";
    cout << "--------------------------\t\t--------------------------\n";
    for (int i = 0; i < playersPerTeam; i++) {
        cout << "| " << left << setw(23) << ("[" + to_string(i) + "] " + teamA.players[i].name) << "|"
             << "\t\t"
             << "| " << setw(23) << ("[" + to_string(i) + "] " + teamB.players[i].name) << "|\n";
    }
    cout << right;
    cout << "--------------------------\t\t--------------------------\n\n";
}

void Game::toss() {
    waitForEnter("Press Enter to toss the coin");
    cout << "\n-----------------------------------\n";
    cout << "|========== Let's Toss ==========|\n";
    cout << "-----------------------------------\n\n";
    cout << "Tossing the coin...\n\n";
    pause(1000);

    int randomValue = rand() % 2;   // 0 or 1
    if (randomValue == 0) {
        cout << "Team-A won the toss.\n\n";
        tossChoice(teamA);
    } else {
        cout << "Team-B won the toss.\n\n";
        tossChoice(teamB);
    }
}

void Game::tossChoice(Team tossWinnerTeam) {
    cout << "Enter 1 to bat or 2 to bowl first.\n";
    cout << "1. Bat\n2. Bowl\n";

    int choice;
    while (true) {
        cout << "Your choice: ";
        choice = takeIntegerInput();
        if (choice == 1 || choice == 2) break;
        cout << "Invalid choice! Please enter 1 or 2.\n";
    }

    bool teamAWon = (tossWinnerTeam.name == teamA.name);
    if (choice == 1) {
        battingTeam = teamAWon ? &teamA : &teamB;
        bowlingTeam = teamAWon ? &teamB : &teamA;
        cout << "\n" << tossWinnerTeam.name << " won the toss and elected to bat first.\n\n";
    } else {
        bowlingTeam = teamAWon ? &teamA : &teamB;
        battingTeam = teamAWon ? &teamB : &teamA;
        cout << "\n" << tossWinnerTeam.name << " won the toss and elected to bowl first.\n\n";
    }
}

void Game::startFirstInnings() {
    cout << "\t\t||| FIRST INNINGS STARTS |||\n\n";
    isFirstInnings = true;
    initializePlayers();
    playInnings();
}

void Game::initializePlayers() {
    // First batsman of batting team and first bowler of bowling team
    batsman = &battingTeam->players[0];
    bowler  = &bowlingTeam->players[0];

    cout << battingTeam->name << " - " << batsman->name << " is batting.\n";
    cout << bowlingTeam->name << " - " << bowler->name << " is bowling.\n\n";
}

void Game::playInnings() {
    for (int i = 0; i < maxBalls; i++) {
        waitForEnter("Press Enter to bowl...");
        cout << "Bowling...\n";
        pause(500);
        bat();

        if (!validateInningsScore()) break;
    }
}

void Game::bat() {
    int runsScored = rand() % 7;    // 0 to 6

    // Update batting team and batsman
    batsman->runsScored += runsScored;
    batsman->ballsPlayed += 1;
    battingTeam->totalRunsScored += runsScored;

    // Update bowling team and bowler
    bowlingTeam->totalBallsBowled += 1;
    bowler->ballsBowled += 1;
    bowler->runsGiven += runsScored;

    if (runsScored != 0) {
        cout << "\n" << bowler->name << " to " << batsman->name << " " << runsScored << " run(s)!\n\n";
        showGameScorecard();
    } else {
        cout << "\n" << bowler->name << " to " << batsman->name << " OUT!\n\n";
        battingTeam->wicketsLost += 1;
        bowler->wicketsTaken += 1;
        showGameScorecard();

        int nextPlayerIndex = battingTeam->wicketsLost;
        if (nextPlayerIndex < playersPerTeam) {
            batsman = &battingTeam->players[nextPlayerIndex];
            cout << batsman->name << " is the new batsman.\n\n";
        }
    }
}

bool Game::validateInningsScore() {
    if (isFirstInnings) {
        if (battingTeam->wicketsLost == playersPerTeam) {
            cout << "\t\t||| ALL OUT! |||\n\n";
            return false;
        }
    } else {
        if (battingTeam->totalRunsScored > bowlingTeam->totalRunsScored) {
            cout << "\t\t||| TARGET CHASED! |||\n\n";
            return false;
        }
        if (battingTeam->wicketsLost == playersPerTeam) {
            cout << "\t\t||| ALL OUT! SECOND INNINGS ENDS |||\n\n";
            return false;
        }
    }
    return true;
}

void Game::showGameScorecard() {
    cout << "--------------------------------------------------------------------------\n";
    cout << "\t" << battingTeam->name << "  " << battingTeam->totalRunsScored << "-"
         << battingTeam->wicketsLost << " (" << bowlingTeam->totalBallsBowled << ")";
    cout << "  |  " << batsman->name << "  " << batsman->runsScored << " (" << batsman->ballsPlayed << ")";
    cout << "\t" << bowler->name << "  " << bowler->ballsBowled << "-" << bowler->runsGiven
         << "-" << bowler->wicketsTaken << "\n";
    cout << "--------------------------------------------------------------------------\n\n";
}

void Game::startSecondInnings() {
    cout << "\t\t||| FIRST INNINGS ENDS |||\n\n";
    cout << battingTeam->name << " scored " << battingTeam->totalRunsScored << "-"
         << battingTeam->wicketsLost << " in " << bowlingTeam->totalBallsBowled << " balls.\n";
    cout << bowlingTeam->name << " needs " << battingTeam->totalRunsScored + 1
         << " runs to win in " << maxBalls << " balls.\n\n";

    waitForEnter("Press Enter to start the second innings");
    cout << "\n\t\t||| SECOND INNINGS STARTS |||\n\n";

    isFirstInnings = false;
    Team *temp = battingTeam;   // swap roles
    battingTeam = bowlingTeam;
    bowlingTeam = temp;

    initializePlayers();
    playInnings();
}

void Game::decideWinner() {
    cout << "\t\t||||||||||||||| MATCH RESULT |||||||||||||||\n\n";
    // Here battingTeam is the team that batted second
    Team *firstBat = bowlingTeam;
    Team *secondBat = battingTeam;

    if (secondBat->totalRunsScored > firstBat->totalRunsScored) {
        int wicketsLeft = playersPerTeam - secondBat->wicketsLost;
        cout << "\t\t" << secondBat->name << " WON THE MATCH by " << wicketsLeft << " wicket(s)!\n\n";
    } else if (firstBat->totalRunsScored > secondBat->totalRunsScored) {
        int margin = firstBat->totalRunsScored - secondBat->totalRunsScored;
        cout << "\t\t" << firstBat->name << " WON THE MATCH by " << margin << " run(s)!\n\n";
    } else {
        cout << "\t\tMATCH TIED!\n\n";
    }
}

void Game::matchSummary() {
    Team *teams[2] = { bowlingTeam, battingTeam };   // batting order: first, second
    Team *opponents[2] = { battingTeam, bowlingTeam };

    cout << "\t\t||||||||||||||| MATCH SUMMARY |||||||||||||||\n\n";
    for (int t = 0; t < 2; t++) {
        Team *bat = teams[t];
        Team *bowl = opponents[t];
        cout << bat->name << "  " << bat->totalRunsScored << "-" << bat->wicketsLost
             << " (" << bowl->totalBallsBowled << " balls)\n";
        cout << "=============================================\n";
        cout << left << setw(15) << "| PLAYER" << setw(16) << "| BATTING" << "| BOWLING\n";
        cout << "---------------------------------------------\n";
        for (int i = 0; i < playersPerTeam; i++) {
            Player &p = bat->players[i];
            string batting = to_string(p.runsScored) + "(" + to_string(p.ballsPlayed) + ")";
            string bowling = to_string(p.ballsBowled) + "-" + to_string(p.runsGiven) + "-"
                           + to_string(p.wicketsTaken);
            cout << "| " << setw(13) << ("[" + to_string(i) + "] " + p.name)
                 << "| " << setw(14) << batting << "| " << bowling << "\n";
        }
        cout << right << "=============================================\n\n";
    }
    cout << "Batting: runs(balls)   Bowling: balls-runs-wickets\n\n";
}

// ---------------- main ----------------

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
