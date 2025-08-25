// ItemTracker.cpp
// Implementation for ItemTracker
#include "ItemTracker.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

ItemTracker::ItemTracker(const std::string& inputPath) : inputPath_(inputPath) {}

bool ItemTracker::Load() {
    freq_.clear();
    std::ifstream in(inputPath_);
    if (!in) {
        std::cerr << "Error: Unable to open input file: " << inputPath_ << std::endl;
        return false;
    }
    std::string word;
    while (in >> word) {
        // Strip punctuation at ends
        while (!word.empty() && ispunct(static_cast<unsigned char>(word.front()))) word.erase(word.begin());
        while (!word.empty() && ispunct(static_cast<unsigned char>(word.back()))) word.pop_back();
        if (word.empty()) continue;
        std::string key = Normalize(word);
        ++freq_[key];
    }
    return true;
}

bool ItemTracker::WriteBackup(const std::string& outPath) const {
    std::ofstream out(outPath);
    if (!out) {
        std::cerr << "Error: Unable to write backup file: " << outPath << std::endl;
        return false;
    }
    for (const auto& kv : freq_) {
        out << kv.first << " " << kv.second << "\n";
    }
    return true;
}

int ItemTracker::GetCount(const std::string& item) const {
    std::string key = Normalize(item);
    auto it = freq_.find(key);
    if (it == freq_.end()) return 0;
    return it->second;
}

std::vector<std::pair<std::string, int>> ItemTracker::GetAllFrequencies() const {
    std::vector<std::pair<std::string, int>> v(freq_.begin(), freq_.end());
    return v;
}

void ItemTracker::PrintAll() const {
    for (const auto& kv : freq_) {
        std::cout << kv.first << " " << kv.second << std::endl;
    }
}

void ItemTracker::PrintHistogram(char symbol, int maxWidth) const {
    if (freq_.empty()) {
        std::cout << "(no data)\n";
        return;
    }
    // Find maximum count for scaling
    int maxCount = 0;
    for (const auto& kv : freq_) maxCount = std::max(maxCount, kv.second);
    double scale = (maxCount > maxWidth) ? (static_cast<double>(maxWidth) / maxCount) : 1.0;

    for (const auto& kv : freq_) {
        int barLen = static_cast<int>(kv.second * scale + 0.5);
        std::cout << kv.first << " ";
        for (int i = 0; i < barLen; ++i) std::cout << symbol;
        // If scaled, show exact count at the end
        if (scale < 1.0) std::cout << " (" << kv.second << ")";
        std::cout << std::endl;
    }
}

std::string ItemTracker::Normalize(const std::string& s) {
    // trim
    size_t start = 0, end = s.size();
    while (start < end && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
    while (end > start && std::isspace(static_cast<unsigned char>(s[end-1]))) --end;
    std::string t = s.substr(start, end - start);
    // lower
    std::transform(t.begin(), t.end(), t.begin(), [](unsigned char c){ return static_cast<char>(std::tolower(c)); });
    return t;
}
