# Sudoku Solver (project)

This repository contains a small C++ Sudoku solver (backtracking) with a minimal web viewer that reads the solver's output. The backend binary is `backend/sudoku_solver` and a root-level wrapper script `solvepattern` will build and run it for convenience.

This README explains how to build, run, and provide puzzles to the solver and how to view results in the browser.

## Tech

* Backend: C++17 (simple backtracking Sudoku solver)
* Frontend: static HTML/CSS/JS (reads `backend/output.txt` and displays a 9x9 board)

## Input format (puzzle files)

The solver accepts a puzzle file with 9 meaningful lines. Each line must contain at least 9 non-whitespace characters; the reader strips whitespace and takes the first 9 non-whitespace characters per line. Use `.` or `0` for empty cells.

Valid examples (both are accepted):

Compact (no spaces):
```
53..7....
6..195...
.98....6.
8...6...3
4..8.3..1
7...2...6
.6....28.
...419..5
....8..79
```

Spaced digits (spaces are ignored by the reader):
```
5 3 . . 7 . . . .
6 . . 1 9 5 . . .
. 9 8 . . . . 6 .
8 . . . 6 . . . 3
4 . . 8 . 3 . . 1
7 . . . 2 . . . 6
. 6 . . . . 2 8 .
. . . 4 1 9 . . 5
. . . . 8 . . 7 9
```

If the file is missing or malformed the solver will fall back to a built-in default puzzle.

## Build

From the project root (recommended) or the `backend` directory you can compile the solver:

```bash
cd "backend"
g++ -std=c++17 -O2 main.cpp -o sudoku_solver
```

Alternatively use the wrapper which will compile if needed (see below).

## Run

You have two main ways to run the solver:

1) Directly (from `backend`):

```bash
# Use default input: backend/puzzle.txt
./sudoku_solver

# Or pass a puzzle file path
./sudoku_solver ../path/to/my_puzzle.txt
```

2) Using the project wrapper (convenient from project root):

```bash
# Build (if missing) and run using the default puzzle (backend/puzzle.txt)
./solvepattern

# Provide a puzzle file to use instead
./solvepattern backend/puzzle.txt
```

Notes:
- `solvepattern` is a zsh script included at project root. To run it from anywhere, copy it to a directory in your PATH (for example `/usr/local/bin`) and make it executable:

```bash
sudo cp ./solvepattern /usr/local/bin/solvepattern
sudo chmod +x /usr/local/bin/solvepattern
# then you can run: solvepattern
```

## Output

When the solver finishes it writes the solved board to `backend/output.txt` in a simple 9×9 format (digits separated by spaces), for example:

```
5 3 4 6 7 8 9 1 2
6 7 2 1 9 5 3 4 8
1 9 8 3 4 2 5 6 7
8 5 9 7 6 1 4 2 3
4 2 6 8 5 3 7 9 1
7 1 3 9 2 4 8 5 6
9 6 1 5 3 7 2 8 4
2 8 7 4 1 9 6 3 5
3 4 5 2 8 6 1 7 9
```

The frontend (`web/`) reads `backend/output.txt` via HTTP and renders the board. See the frontend section below for how to serve the files.

## Frontend (view solved board)

The web viewer is static and must be served over HTTP to avoid CORS/file access issues. Quick options:

- VS Code Live Server: open the project folder and "Open with Live Server" on `web/index.html`.
- Python simple server (from project root):

```bash
python3 -m http.server 8000
# then open http://localhost:8000/web/index.html
```

Click the "Load / Reload" button in the viewer to fetch the latest `backend/output.txt`.

## Troubleshooting

- Permission errors running `./solvepattern`: make it executable `chmod +x solvepattern`.
- If `backend/output.txt` is unchanged after running the solver: ensure you ran the solver from the project root or `backend` (paths are relative); re-run `./solvepattern` and check the terminal logs.
- If the browser reports fetch/CORS errors: make sure you opened the page via `http://localhost:...` (not `file://`).

## Examples

Build and run using wrapper (project root):

```bash
./solvepattern
```

Build and run with a custom puzzle:

```bash
./solvepattern backend/puzzle.txt
```

Or compile & run manually from backend:

```bash
cd backend
g++ -std=c++17 -O2 main.cpp -o sudoku_solver
./sudoku_solver
```

If you'd like the solver to accept a single-line 81-character puzzle format or want the frontend to POST puzzles to the backend and receive results, I can add those features — tell me which one you prefer.
