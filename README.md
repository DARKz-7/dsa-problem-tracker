# DSA Problem Tracker — CLI Tool

A command-line application written in **C++** to track and organize Data Structures & Algorithms (DSA) practice problems, with a built-in analytics dashboard.

## Features

- **Add problems** with name, topic, difficulty, and personal notes
- **Mark problems as solved** by ID
- **List problems** with optional topic-based filtering
- **Analytics dashboard** showing progress by difficulty and topic with ASCII progress bars
- **Persistent storage** — all data saved to a local CSV file, survives across sessions
- **Delete problems** by ID

## Demo

```
╔══════════════════════════════════╗
║      DSA Problem Tracker CLI     ║
╚══════════════════════════════════╝

1. Add Problem
2. Mark as Solved
3. List Problems
4. Analytics Dashboard
5. Delete Problem
0. Exit

====== DSA Progress Dashboard ======
Total Problems : 10
Solved         : 6 / 10 (60%)

-- By Difficulty --
Easy   : 3 / 3 solved
Medium : 2 / 5 solved
Hard   : 1 / 2 solved

-- By Topic --
Arrays            [########..]  4/5
Trees             [######....]  3/5
DP                [##........]  1/5
====================================
```

## Build & Run

**Requirements:** g++ with C++17 support

```bash
# Compile
g++ -std=c++17 -o dsa_tracker dsa_tracker.cpp

# Run
./dsa_tracker
```

## Concepts Used

| Concept | Usage |
|---|---|
| OOP (Classes) | `DSATracker` class encapsulates all data and logic |
| STL `vector` | Stores the list of problems in memory |
| STL `map` | Tracks per-topic statistics for the analytics dashboard |
| STL `find_if` + Lambda | Searches problems by ID efficiently |
| File I/O (`fstream`) | Persists problems to a CSV file across sessions |
| Enums | Represents difficulty levels (Easy, Medium, Hard) cleanly |
| `istringstream` | Parses CSV lines into structured Problem objects |

## File Structure

```
dsa-problem-tracker/
├── dsa_tracker.cpp   # Main source file
└── problems.csv      # Auto-generated on first run, stores your data
```

## Why I Built This

As a student solving DSA problems across multiple platforms, I found it hard to track what I'd solved, what topics I was weak in, and what needed revisiting. This tool gives a clean local solution with no account or internet required.

---

*Built by Eklavya Joshi | IIT Kharagpur*
