/*
 * DSA Problem Tracker - CLI Tool
 * Author: Eklavya Joshi
 * A command-line application to track DSA practice problems with analytics.
 *
 * Concepts used: STL (map, vector, set), File I/O, OOP, structs, enums
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <iomanip>
using namespace std;

// ─── Data Structures ────────────────────────────────────────────────────────

enum Difficulty { EASY, MEDIUM, HARD };

string diffToStr(Difficulty d) {
    if (d == EASY)   return "Easy";
    if (d == MEDIUM) return "Medium";
    return "Hard";
}

Difficulty strToDiff(const string& s) {
    if (s == "Easy")   return EASY;
    if (s == "Medium") return MEDIUM;
    return HARD;
}

struct Problem {
    int         id;
    string      name;
    string      topic;       // e.g. Arrays, Trees, DP
    Difficulty  difficulty;
    bool        solved;
    string      notes;       // optional personal notes
};

// ─── Tracker Class ───────────────────────────────────────────────────────────

class DSATracker {
private:
    vector<Problem>  problems;
    int              nextId;
    const string     FILE_NAME = "problems.csv";

    // Save all problems to CSV file
    void saveToFile() {
        ofstream file(FILE_NAME);
        if (!file.is_open()) {
            cout << "[Error] Could not open file for saving.\n";
            return;
        }
        // Header
        file << "id,name,topic,difficulty,solved,notes\n";
        for (const auto& p : problems) {
            // Wrap notes in quotes to handle commas inside
            file << p.id << ","
                 << p.name << ","
                 << p.topic << ","
                 << diffToStr(p.difficulty) << ","
                 << (p.solved ? "1" : "0") << ","
                 << "\"" << p.notes << "\"\n";
        }
        file.close();
    }

    // Load problems from CSV file on startup
    void loadFromFile() {
        ifstream file(FILE_NAME);
        if (!file.is_open()) return; // first run, no file yet

        string line;
        getline(file, line); // skip header
        while (getline(file, line)) {
            if (line.empty()) continue;
            istringstream ss(line);
            string token;
            Problem p;

            getline(ss, token, ','); p.id         = stoi(token);
            getline(ss, token, ','); p.name        = token;
            getline(ss, token, ','); p.topic       = token;
            getline(ss, token, ','); p.difficulty  = strToDiff(token);
            getline(ss, token, ','); p.solved      = (token == "1");

            // Notes may contain commas, wrapped in quotes
            getline(ss, token);
            if (!token.empty() && token.front() == '"' && token.back() == '"')
                token = token.substr(1, token.size() - 2);
            p.notes = token;

            problems.push_back(p);
            nextId = max(nextId, p.id + 1);
        }
        file.close();
    }

public:
    DSATracker() : nextId(1) {
        loadFromFile();
    }

    // ── Add a new problem ──────────────────────────────────────────────────
    void addProblem() {
        Problem p;
        p.id     = nextId++;
        p.solved = false;

        cout << "\nProblem Name: ";
        cin.ignore();
        getline(cin, p.name);

        cout << "Topic (e.g. Arrays, Trees, DP, Graphs): ";
        getline(cin, p.topic);

        cout << "Difficulty (Easy / Medium / Hard): ";
        string diff; getline(cin, diff);
        // Default to Medium if invalid input
        if (diff == "Easy" || diff == "Hard") p.difficulty = strToDiff(diff);
        else p.difficulty = MEDIUM;

        cout << "Notes (optional, press Enter to skip): ";
        getline(cin, p.notes);

        problems.push_back(p);
        saveToFile();
        cout << "\n[+] Problem added with ID " << p.id << "\n";
    }

    // ── Mark a problem as solved ───────────────────────────────────────────
    void markSolved() {
        cout << "\nEnter Problem ID to mark as solved: ";
        int id; cin >> id;

        for (auto& p : problems) {
            if (p.id == id) {
                p.solved = true;
                saveToFile();
                cout << "[✓] \"" << p.name << "\" marked as solved!\n";
                return;
            }
        }
        cout << "[!] Problem ID " << id << " not found.\n";
    }

    // ── List all problems (optionally filter by topic) ─────────────────────
    void listProblems() {
        if (problems.empty()) {
            cout << "\nNo problems tracked yet. Add some!\n";
            return;
        }

        cout << "\nFilter by topic? (Enter topic name or press Enter for all): ";
        cin.ignore();
        string filter; getline(cin, filter);

        cout << "\n" << left
             << setw(5)  << "ID"
             << setw(35) << "Name"
             << setw(15) << "Topic"
             << setw(10) << "Diff"
             << setw(10) << "Status"
             << "\n";
        cout << string(75, '-') << "\n";

        for (const auto& p : problems) {
            if (!filter.empty() && p.topic != filter) continue;
            cout << left
                 << setw(5)  << p.id
                 << setw(35) << p.name
                 << setw(15) << p.topic
                 << setw(10) << diffToStr(p.difficulty)
                 << setw(10) << (p.solved ? "Solved" : "Pending")
                 << "\n";
        }
    }

    // ── Analytics dashboard ────────────────────────────────────────────────
    void showAnalytics() {
        if (problems.empty()) {
            cout << "\nNo data to analyze yet.\n";
            return;
        }

        int total = problems.size();
        int solved = 0, easy = 0, medium = 0, hard = 0;
        int solvedEasy = 0, solvedMedium = 0, solvedHard = 0;

        // Collect unique topics
        map<string, pair<int,int>> topicStats; // topic -> {total, solved}

        for (const auto& p : problems) {
            if (p.solved) solved++;
            if (p.difficulty == EASY)   { easy++;   if (p.solved) solvedEasy++; }
            if (p.difficulty == MEDIUM) { medium++; if (p.solved) solvedMedium++; }
            if (p.difficulty == HARD)   { hard++;   if (p.solved) solvedHard++; }
            topicStats[p.topic].first++;
            if (p.solved) topicStats[p.topic].second++;
        }

        cout << "\n====== DSA Progress Dashboard ======\n";
        cout << "Total Problems : " << total  << "\n";
        cout << "Solved         : " << solved << " / " << total
             << " (" << (total ? 100*solved/total : 0) << "%)\n";
        cout << "\n-- By Difficulty --\n";
        cout << "Easy   : " << solvedEasy   << " / " << easy   << " solved\n";
        cout << "Medium : " << solvedMedium << " / " << medium << " solved\n";
        cout << "Hard   : " << solvedHard   << " / " << hard   << " solved\n";
        cout << "\n-- By Topic --\n";

        for (const auto& entry : topicStats) {
            int t = entry.second.first;
            int s = entry.second.second;
            // Simple ASCII progress bar (10 chars wide)
            int filled = t ? (10 * s / t) : 0;
            string bar = "[" + string(filled, '#') + string(10 - filled, '.') + "]";
            cout << left << setw(18) << entry.first
                 << bar << "  " << s << "/" << t << "\n";
        }
        cout << "====================================\n";
    }

    // ── Delete a problem ───────────────────────────────────────────────────
    void deleteProblem() {
        cout << "\nEnter Problem ID to delete: ";
        int id; cin >> id;

        auto it = find_if(problems.begin(), problems.end(),
                          [id](const Problem& p){ return p.id == id; });
        if (it == problems.end()) {
            cout << "[!] Problem ID " << id << " not found.\n";
            return;
        }
        cout << "[-] Deleted: \"" << it->name << "\"\n";
        problems.erase(it);
        saveToFile();
    }
};

// ─── Main Menu ───────────────────────────────────────────────────────────────

int main() {
    DSATracker tracker;
    int choice = 0;

    cout << "╔══════════════════════════════════╗\n";
    cout << "║      DSA Problem Tracker CLI     ║\n";
    cout << "╚══════════════════════════════════╝\n";

    while (true) {
        cout << "\n1. Add Problem\n"
             << "2. Mark as Solved\n"
             << "3. List Problems\n"
             << "4. Analytics Dashboard\n"
             << "5. Delete Problem\n"
             << "0. Exit\n"
             << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: tracker.addProblem();    break;
            case 2: tracker.markSolved();    break;
            case 3: tracker.listProblems();  break;
            case 4: tracker.showAnalytics(); break;
            case 5: tracker.deleteProblem(); break;
            case 0:
                cout << "Goodbye!\n";
                return 0;
            default:
                cout << "[!] Invalid choice.\n";
        }
    }
}
