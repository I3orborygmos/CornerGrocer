
Corner Grocer - Frequency Analyzer (C++)

Build
-----
- Open in Visual Studio as a new Console App and add `main.cpp`, `ItemTracker.h`, `ItemTracker.cpp` to the project.
- Set C++ language standard to C++17 or newer.
- Ensure `CS210_Project_Three_Input_File.txt` sits next to the built executable (Debug/Release output).

Run
---
- On launch, the program parses the input file and writes `frequency.dat` automatically.
- Use the menu:
  1. Look up a single item
  2. Print all frequencies
  3. Print histogram
  4. Exit

Notes
-----
- Matching is case-insensitive.
- Histogram scales bars if counts are very large (shows exact counts in parentheses when scaled).
