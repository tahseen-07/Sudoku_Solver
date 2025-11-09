// Simplified single-file Sudoku solver
// Reads puzzle from command-line argument or default "puzzle.txt"

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cctype>
#include <algorithm>
#include <sstream>
#include <iomanip>
using namespace std;

int grid[9][9];

bool readFromFile(const string &path) {
    ifstream in(path);
    if (!in.is_open()) return false;
    string line;
    vector<string> lines;
    while (getline(in, line)) {
        string s;
        for (char ch : line) if (!isspace((unsigned char)ch)) s.push_back(ch);
        if (!s.empty()) lines.push_back(s);
        if (lines.size() == 9) break;
    }
    in.close();
    if (lines.size() < 9) return false;
    for (int r = 0; r < 9; ++r) {
        string &s = lines[r];
        if ((int)s.size() < 9) return false;
        for (int c = 0; c < 9; ++c) {
            char ch = s[c];
            if (ch == '.' || ch == '0') grid[r][c] = 0;
            else if (ch >= '1' && ch <= '9') grid[r][c] = ch - '0';
            else return false;
        }
    }
    return true;
}

void loadDefault() {
    vector<string> p = {
        "530070000","600195000","098000060","800060003","400803001",
        "700020006","060000280","000419005","000080079"
    };
    for (int r = 0; r < 9; ++r)
        for (int c = 0; c < 9; ++c)
            grid[r][c] = (p[r][c] == '0') ? 0 : (p[r][c] - '0');
}

void printGrid() {
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            char ch = grid[r][c] ? char('0' + grid[r][c]) : '.';
            cout << ch;
            if (c == 2 || c == 5) cout << ' ';
        }
        cout << '\n';
        if (r == 2 || r == 5) cout << '\n';
    }
}

bool isValid(int row, int col, int val) {
    for (int c = 0; c < 9; ++c) if (grid[row][c] == val) return false;
    for (int r = 0; r < 9; ++r) if (grid[r][col] == val) return false;
    int sr = (row/3)*3, sc = (col/3)*3;
    for (int r = sr; r < sr+3; ++r)
        for (int c = sc; c < sc+3; ++c)
            if (grid[r][c] == val) return false;
    return true;
}

bool findEmpty(int &r, int &c) {
    for (r = 0; r < 9; ++r)
        for (c = 0; c < 9; ++c)
            if (grid[r][c] == 0) return true;
    return false;
}

bool solve() {
    int r, c;
    if (!findEmpty(r,c)) return true;
    for (int v = 1; v <= 9; ++v) {
        if (isValid(r,c,v)) {
            grid[r][c] = v;
            if (solve()) return true;
            grid[r][c] = 0;
        }
    }
    return false;
}

void writeToStream(ostream &os) {
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            os << (grid[r][c] ? char('0'+grid[r][c]) : '.');
            if (c < 8) os << ' ';
        }
        os << '\n';
    }
}

int main(int argc, char** argv) {
    string inputFile = "puzzle.txt";
    if (argc >= 2 && argv[1]) inputFile = argv[1];
    if (!readFromFile(inputFile)) {
        cout << "Warning: Could not read a valid puzzle from " << inputFile << ". Using a default puzzle." << endl;
        loadDefault();
    }
    cout << "Input puzzle:" << endl;
    printGrid();
    cout << "Solving..." << endl;
    bool solved = solve();
    ofstream out("output.txt");
    if (!out.is_open()) { cerr << "Error: could not write output.txt" << endl; return 1; }
    if (solved) {
        cout << "Solved puzzle:" << endl;
        printGrid();
        writeToStream(out);
        cout << "Result saved to backend/output.txt" << endl;
    } else {
        cout << "No solution found for the given puzzle." << endl;
        out << "No solution found." << endl;
    }
    return 0;
}
