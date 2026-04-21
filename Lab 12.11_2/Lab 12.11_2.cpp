// Lab 12.11_2.cpp : This file contains the 'main' function. Program execution begins and ends there.
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

// Structure for coordinates
struct Point {
    int row, col;
};

// Node for a binary tree (used for both Maze Layout and Path Tracking)
struct TreeNode {
    Point coord;
    bool isOpen;
    TreeNode* left, * right;
};

// --- TREE FUNCTIONS ---

// Function to insert a node into the tree
TreeNode* insertTreeNode(TreeNode* node, Point p, bool open) {
    if (!node) return new TreeNode{ p, open, nullptr, nullptr };

    // Unique key for the tree: row * 1000 + col
    int val = p.row * 1000 + p.col;
    int currVal = node->coord.row * 1000 + node->coord.col;

    if (val < currVal) node->left = insertTreeNode(node->left, p, open);
    else if (val > currVal) node->right = insertTreeNode(node->right, p, open);
    return node;
}

// Function to search if a cell is open in the maze tree
bool checkIsCellOpen(TreeNode* root, int r, int c) {
    if (!root) return false;
    int val = r * 1000 + c;
    int currVal = root->coord.row * 1000 + root->coord.col;

    if (val == currVal) return root->isOpen;
    if (val < currVal) return checkIsCellOpen(root->left, r, c);
    return checkIsCellOpen(root->right, r, c);
}

// Function to check if we have already visited this cell (search in visitedTree)
bool isAlreadyVisited(TreeNode* root, int r, int c) {
    if (!root) return false;
    int val = r * 1000 + c;
    int currVal = root->coord.row * 1000 + root->coord.col;

    if (val == currVal) return true;
    if (val < currVal) return isAlreadyVisited(root->left, r, c);
    return isAlreadyVisited(root->right, r, c);
}

// --- MAZE SOLVER USING BINARY TREE ---

bool solveMaze(int r, int c, int rows, int cols, TreeNode* maze, TreeNode*& visitedTree) {
    // 1. Check boundaries and if the cell is a wall (using maze tree)
    if (r < 0 || r >= rows || c < 0 || c >= cols || !checkIsCellOpen(maze, r, c)) {
        return false;
    }

    // 2. Check if this cell was already visited (using visited tree)
    if (isAlreadyVisited(visitedTree, r, c)) {
        return false;
    }

    // 3. Mark current cell as visited by adding it to the visitedTree
    visitedTree = insertTreeNode(visitedTree, { r, c }, true);

    // Print current progress
    cout << "Visiting: (" << r << "," << c << ")" << endl;

    // 4. Exit condition: reached any edge (and it's not the very first step)
    if (r == 0 || r == rows - 1 || c == 0 || c == cols - 1) {
        cout << "\n>>> Success! Exit found at: (" << r << "," << c << ")" << endl;
        return true;
    }

    // 5. Recursive exploration: Down, Up, Right, Left
    if (solveMaze(r + 1, c, rows, cols, maze, visitedTree) ||
        solveMaze(r - 1, c, rows, cols, maze, visitedTree) ||
        solveMaze(r, c + 1, rows, cols, maze, visitedTree) ||
        solveMaze(r, c - 1, rows, cols, maze, visitedTree)) {
        return true;
    }

    return false;
}

// --- MAIN INTERFACE ---

int main() {
    int choice;
    int mazeRows = 0, mazeCols = 0;
    TreeNode* mazeTree = nullptr;
    TreeNode* pathTree = nullptr;

    do {
        cout << "\n--- MAZE SOLVER (TREE EDITION) ---" << endl;
        cout << "1. Load maze from file" << endl;
        cout << "2. Find path using Binary Tree" << endl;
        cout << "3. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            string fileName;
            cout << "Enter filename: "; cin >> fileName;
            ifstream file(fileName);
            if (!file.is_open()) {
                cout << "Error: File not found!" << endl;
                continue;
            }
            file >> mazeRows >> mazeCols;
            for (int i = 0; i < mazeRows; i++) {
                for (int j = 0; j < mazeCols; j++) {
                    int val; file >> val;
                    mazeTree = insertTreeNode(mazeTree, { i, j }, val == 0);
                }
            }
            cout << "Maze loaded into Binary Tree!" << endl;
            file.close();
        }
        else if (choice == 2) {
            if (!mazeTree) {
                cout << "Error: Load maze first!" << endl;
                continue;
            }
            int sR, sC;
            cout << "Start coordinates (row col): "; cin >> sR >> sC;

            pathTree = nullptr; // Reset visited path for new search
            if (!solveMaze(sR, sC, mazeRows, mazeCols, mazeTree, pathTree)) {
                cout << "No path found from this point." << endl;
            }
        }
    } while (choice != 3);

    return 0;
}