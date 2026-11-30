
#include <iostream>
using namespace std;

#define N 9

// Function to print Sudoku grid
void printGrid(int grid[N][N])
{
    cout << "\n===== SUDOKU SOLUTION =====\n";

    for (int row = 0; row < N; row++)
    {
        for (int col = 0; col < N; col++)
        {
            cout << grid[row][col] << " ";

            if ((col + 1) % 3 == 0)
                cout << "  ";
        }

        cout << endl;

        if ((row + 1) % 3 == 0)
            cout << endl;
    }
}

// Check whether number is safe
bool isSafe(int grid[N][N], int row,
            int col, int num)
{
    // Check row
    for (int x = 0; x < N; x++)
    {
        if (grid[row][x] == num)
            return false;
    }

    // Check column
    for (int x = 0; x < N; x++)
    {
        if (grid[x][col] == num)
            return false;
    }

    // Check 3x3 subgrid
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (grid[startRow + i][startCol + j] == num)
                return false;
        }
    }

    return true;
}

// Backtracking function
bool solveSudoku(int grid[N][N])
{
    int row, col;
    bool empty = false;

    // Find empty cell
    for (row = 0; row < N; row++)
    {
        for (col = 0; col < N; col++)
        {
            if (grid[row][col] == 0)
            {
                empty = true;
                break;
            }
        }

        if (empty)
            break;
    }

    // If no empty cell, puzzle is solved
    if (!empty)
        return true;

    // Try numbers from 1 to 9
    for (int num = 1; num <= 9; num++)
    {
        if (isSafe(grid, row, col, num))
        {
            grid[row][col] = num;

            if (solveSudoku(grid))
                return true;

            // Backtrack
            grid[row][col] = 0;
        }
    }

    return false;
}

// Main function
int main()
{
    int grid[N][N] =
    {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    cout << "===== SUDOKU PUZZLE =====\n";
    printGrid(grid);

    if (solveSudoku(grid))
    {
        cout << "\nSudoku Solved Successfully!";
        printGrid(grid);
    }
    else
    {
        cout << "\nNo solution exists!";
    }

    return 0;
}
