// main.cpp
// Corner Grocer - Frequency Analyzer (Console App)
// Author: Connor McDonald
// Date: 2025-08-17
// Build: C++17 or later
//
// Functional Requirements Implemented:
// 1) Option 1: Query frequency for a specific item.
// 2) Option 2: Print all items and counts.
// 3) Option 3: Print a histogram using asterisks (scaled for large counts).
// 4) Option 4: Exit.
// Additionally, writes frequency.dat at startup to back up computed frequencies.
//
// Usage: Place the provided input file "CS210_Project_Three_Input_File.txt" in the same directory as the executable.
//

#include <iostream>
#include <limits>
#include <string>
#include "ItemTracker.h"

// Safe integer input helper
int ReadMenuChoice() {
    int choice;
    while (true) {
        std::cout << "\nEnter choice (1-4): ";
        if (std::cin >> choice && choice >= 1 && choice <= 4) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return choice;
        }
        std::cout << "Invalid input. Please enter a number 1-4.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main() {
    const std::string inputFile = "CS210_Project_Three_Input_File.txt";
    ItemTracker tracker(inputFile);

    if (!tracker.Load()) {
        std::cout << "Exiting due to missing/invalid input file.\n";
        return 1;
    }
    // Create backup file at startup
    tracker.WriteBackup("frequency.dat");

    std::cout << "=============================\n";
    std::cout << "   Corner Grocer Analyzer\n";
    std::cout << "=============================\n";

    bool running = true;
    while (running) {
        std::cout << "\nMenu:\n";
        std::cout << "  1) Look up the frequency of an item\n";
        std::cout << "  2) Print all item frequencies\n";
        std::cout << "  3) Print histogram\n";
        std::cout << "  4) Exit\n";

        int choice = ReadMenuChoice();
        switch (choice) {
            case 1: {
                std::cout << "Enter item to search: ";
                std::string query;
                std::getline(std::cin, query);
                int count = tracker.GetCount(query);
                std::cout << query << " => " << count << std::endl;
                break;
            }
            case 2: {
                std::cout << "\nItem Frequencies:\n";
                tracker.PrintAll();
                break;
            }
            case 3: {
                std::cout << "\nHistogram (asterisks):\n";
                tracker.PrintHistogram('*', 60);
                break;
            }
            case 4: {
                running = false;
                break;
            }
            default:
                // Should never reach here due to validation
                break;
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
