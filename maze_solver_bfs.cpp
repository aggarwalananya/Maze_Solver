#include <iostream>
#include <vector>
#include <queue>
#include <cstdlib>
#include <ctime>
using namespace std;

const int ROWS = 10;
const int COLS = 10;

// 0 = open path, 1 = wall
vector<vector<int>> maze;
vector<vector<pair<int,int>>> parent;
vector<vector<bool>> visited;

struct Point {
    int row, col;
};

void generateMaze() {
    maze.assign(ROWS, vector<int>(COLS, 0));
    srand(time(0));

    // Randomly place walls (about 25% of cells)
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (rand() % 100 < 25) maze[i][j] = 1;
        }
    }

    // Ensure start and end are always open
    maze[0][0] = 0;
    maze[ROWS - 1][COLS - 1] = 0;
}

void printMaze(vector<vector<char>> &display) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            cout << display[i][j] << " ";
        }
        cout << "\n";
    }
}

bool isValid(int row, int col) {
    return row >= 0 && row < ROWS && col >= 0 && col < COLS && maze[row][col] == 0 && !visited[row][col];
}

bool bfsSolve(Point start, Point end) {
    visited.assign(ROWS, vector<bool>(COLS, false));
    parent.assign(ROWS, vector<pair<int,int>>(COLS, {-1,-1}));

    queue<Point> q;
    q.push(start);
    visited[start.row][start.col] = true;

    int dRow[] = {-1, 1, 0, 0};
    int dCol[] = {0, 0, -1, 1};

    while (!q.empty()) {
        Point current = q.front();
        q.pop();

        if (current.row == end.row && current.col == end.col) {
            return true;
        }

        for (int i = 0; i < 4; i++) {
            int newRow = current.row + dRow[i];
            int newCol = current.col + dCol[i];

            if (isValid(newRow, newCol)) {
                visited[newRow][newCol] = true;
                parent[newRow][newCol] = {current.row, current.col};
                q.push({newRow, newCol});
            }
        }
    }
    return false;
}

void printSolution(Point start, Point end) {
    vector<vector<char>> display(ROWS, vector<char>(COLS, '.'));

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) display[i][j] = '#';
        }
    }

    // Trace path backwards from end to start
    Point trace = end;
    while (!(trace.row == start.row && trace.col == start.col)) {
        display[trace.row][trace.col] = '*';
        trace = {parent[trace.row][trace.col].first, parent[trace.row][trace.col].second};
    }

    display[start.row][start.col] = 'S';
    display[end.row][end.col] = 'E';

    printMaze(display);
}

int main() {
    cout << "===== Maze Solver (BFS Pathfinding) =====\n\n";

    generateMaze();

    cout << "Generated Maze (# = wall, . = open path):\n";
    vector<vector<char>> initialDisplay(ROWS, vector<char>(COLS));
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            initialDisplay[i][j] = (maze[i][j] == 1) ? '#' : '.';
    printMaze(initialDisplay);

    Point start = {0, 0};
    Point end = {ROWS - 1, COLS - 1};

    cout << "\nSolving maze using BFS...\n\n";

    if (bfsSolve(start, end)) {
        cout << "Path found! (S = start, E = end, * = path)\n\n";
        printSolution(start, end);
    } else {
        cout << "No path exists between start and end in this maze.\n";
        cout << "Try running the program again for a new random maze.\n";
    }

    return 0;
}
