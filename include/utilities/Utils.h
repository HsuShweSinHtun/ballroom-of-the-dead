// Utils.h - small helper functions used by several classes
#pragma once

#include <algorithm>
#include <cctype>
#include <ctime>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace Utils {

// Split a string on a delimiter (keeps empty fields, including the last one)
inline std::vector<std::string> split(const std::string& s, char delim) {
    std::vector<std::string> parts;
    std::string current;
    for (char c : s) {
        if (c == delim) {
            parts.push_back(current);
            current.clear();
        } else {
            current += c;
        }
    }
    parts.push_back(current);
    return parts;
}

inline std::string join(const std::vector<std::string>& items, const std::string& sep) {
    std::string result;
    for (size_t i = 0; i < items.size(); ++i) {
        if (i > 0) result += sep;
        result += items[i];
    }
    return result;
}

inline int toInt(const std::string& s, int fallback = 0) {
    try {
        return std::stoi(s);
    } catch (...) {
        return fallback;
    }
}

inline std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

inline std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// Random integer in [lo, hi]
inline int randomInt(int lo, int hi) {
    if (lo > hi) std::swap(lo, hi);
    thread_local std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(lo, hi);
    return dist(rng);
}

inline std::string currentDateTime() {
    char buffer[32];
    std::time_t now = std::time(nullptr);
    std::tm tmBuf{};
#ifdef _WIN32
    localtime_s(&tmBuf, &now);
#else
    localtime_r(&now, &tmBuf);
#endif
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", &tmBuf);
    return std::string(buffer);
}

inline std::string formatDuration(int seconds) {
    return std::to_string(seconds / 60) + " min " + std::to_string(seconds % 60) + " sec";
}

inline std::string padRight(std::string s, size_t width) {
    if (s.size() > width) return s.substr(0, width);
    s.append(width - s.size(), ' ');
    return s;
}

inline std::string padLeft(std::string s, size_t width) {
    if (s.size() > width) return s.substr(0, width);
    return std::string(width - s.size(), ' ') + s;
}

inline bool isValidUsername(const std::string& name) {
    if (name.size() < 3 || name.size() > 15) return false;
    for (char c : name)
        if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_') return false;
    return true;
}

}  // namespace Utils
