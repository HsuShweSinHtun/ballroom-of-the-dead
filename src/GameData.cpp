#include "GameData.h"
#include "ui/Colors.h"
#include "utilities/Terminal.h"
#include "utilities/Utils.h"

#include <algorithm>
#include <filesystem>

using namespace std;

namespace {

string ResolveDataDir() {
    namespace fs = std::filesystem;
    string exeDirStr = Terminal::GetExecutableDir();
    if (exeDirStr.empty()) return "data/";

    fs::path exeDir(exeDirStr);
    const fs::path candidates[] = {
        exeDir / "data",
        exeDir.parent_path() / "data",
        exeDir.parent_path().parent_path() / "data",
    };

    std::error_code ec;
    for (const fs::path& candidate : candidates) {
        if (fs::is_directory(candidate, ec)) return candidate.string() + '/';
    }
    return (exeDir / "data").string() + '/';
}

}  // namespace

GameData::GameData()
    : fileManager(ResolveDataDir()),
      reporter(fileManager),
      sessionStart(0),
      hasActiveSession(false),
      noticeColor(WHITE) {}

void GameData::Init() {
    fileManager.ensureFiles();
    catalog = fileManager.loadWeapons();
    if (catalog.empty()) catalog.push_back(Weapon("Pistol", 8, 40, 0));
}

void GameData::StartSession() {
    sessionStart = time(nullptr);
    hasActiveSession = true;
}

void GameData::EndSession() {
    hasActiveSession = false;
    sessionStart = 0;
}

int GameData::GetCurrentPlaySeconds() const {
    int elapsed = (hasActiveSession && sessionStart > 0)
                      ? max(0, static_cast<int>(time(nullptr) - sessionStart))
                      : 0;
    return player.getPlaySeconds() + elapsed;
}

void GameData::UpdatePlaytime() {
    if (!hasActiveSession || sessionStart == 0) return;
    time_t now = time(nullptr);
    int elapsed = max(0, static_cast<int>(now - sessionStart));
    player.addPlaytime(elapsed);
    sessionStart = now;
}

void GameData::SaveProgress() {
    if (!hasActiveSession || player.getUsername().empty()) return;
    UpdatePlaytime();
    fileManager.savePlayer(player);
}

string GameData::GenerateInProgressReport() {
    UpdatePlaytime();
    string date = Utils::currentDateTime();
    string report = reporter.generateReport(player, "IN PROGRESS", player.getPlaySeconds(), date);
    reporter.saveReport(report);
    reporter.updateLeaderboard(player);
    if (hasActiveSession && !player.getUsername().empty()) fileManager.savePlayer(player);
    return report;
}

void GameData::GiveStarterWeapon() { player.getInventory().addWeapon(catalog[0]); }

void GameData::SetNotice(const string& text, int color) {
    notice = text;
    noticeColor = color;
}
