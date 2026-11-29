// FileManager.h - all reading and writing of the .txt data files
#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include <vector>
#include "actor/Player.h"
#include "items/Weapon.h"

struct LeaderboardEntry {
    std::string username;
    int score;
    // Operator overloading: lets us sort entries from highest to lowest score
    bool operator>(const LeaderboardEntry& other) const { return score > other.score; }
};

class FileManager {
private:
    std::string dataDir;

    std::string path(const std::string& fileName) const { return dataDir + fileName; }

public:
    explicit FileManager(const std::string& directory = "data/");

    void ensureFiles();  // creates the data folder and any missing files

    // players.txt
    bool playerExists(const std::string& username) const;
    bool loadPlayer(const std::string& username, Player& out) const;  // search + read
    void savePlayer(const Player& player);                            // update or add

    // weapons.txt
    std::vector<Weapon> loadWeapons() const;

    // game_history.txt and reports.txt (append only)
    void appendHistory(const std::string& line);
    void appendReport(const std::string& text);
    std::string readReports() const;

    // leaderboard.txt
    std::vector<LeaderboardEntry> loadLeaderboard() const;
    void saveLeaderboard(const std::vector<LeaderboardEntry>& entries);
};

#endif
