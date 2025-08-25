// ItemTracker.h
// Corner Grocer - Frequency Analyzer
// Author: Connor McDonald
// Date: 2025-08-17
// Description: Class declaration for tracking item frequencies from a text file.
// This class encapsulates file parsing, frequency counting, and formatted outputs.

#ifndef ITEMTRACKER_H
#define ITEMTRACKER_H

#include <string>
#include <map>
#include <vector>

class ItemTracker {
public:
    // Construct with the path to the input file (e.g., "CS210_Project_Three_Input_File.txt")
    explicit ItemTracker(const std::string& inputPath);

    // Load items from file and build frequency table. Returns true on success.
    bool Load();

    // Write backup "frequency.dat" immediately after loading; returns true on success.
    bool WriteBackup(const std::string& outPath = "frequency.dat") const;

    // Get frequency for a single item; returns 0 if not found (case-insensitive match)
    int GetCount(const std::string& item) const;

    // Get a sorted vector of pairs (item, count) in alphabetical order.
    std::vector<std::pair<std::string, int>> GetAllFrequencies() const;

    // Print frequencies as "Item Count" lines to std::cout
    void PrintAll() const;

    // Print histogram using asterisks (or custom symbol). For large counts, clamps to a maxWidth.
    void PrintHistogram(char symbol = '*', int maxWidth = 60) const;

private:
    // Normalizes item text (trim, lower-case). Only used internally.
    static std::string Normalize(const std::string& s);

    std::string inputPath_;
    std::map<std::string, int> freq_; // keeps alphabetical order by key
};

#endif // ITEMTRACKER_H
