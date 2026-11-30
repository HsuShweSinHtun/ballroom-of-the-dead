// ReportGenerator.h - end-of-game report and leaderboard data
#pragma once

#include <string>
#include <vector>
#include "actor/Player.h"
#include "utilities/FileManager.h"

class ReportGenerator {
private:
    FileManager& fileManager;

public:
    explicit ReportGenerator(FileManager& fm);

    std::string generateReport(const Player& player, bool won, int durationSeconds,
                               const std::string& date) const;
    std::string generateReport(const Player& player, const char* status, int durationSeconds,
                               const std::string& date) const;
    std::string generateReport(const Player& player, const std::string& status,
                               int durationSeconds, const std::string& date) const;
    void saveReport(const std::string& report);
    void updateLeaderboard(const Player& player);
    std::vector<LeaderboardEntry> getTopPlayers(int topN) const;  // sorted, highest score first
};
