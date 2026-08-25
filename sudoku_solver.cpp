#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int grid[9][9];

// print the sudoku grid
void printGrid()
{
    cout << "-------------------------" << endl;
    for (int i = 0; i < 9; i++)
    {
        cout << "| ";
        for (int j = 0; j < 9; j++)
        {
            cout << grid[i][j] << " ";
            if ((j + 1) % 3 == 0)
                cout << "| ";
        }
        cout << endl;
        if ((i + 1) % 3 == 0)
            cout << "-------------------------" << endl;
    }
}

// check if placing num at grid[row][col] is valid
bool isValid(int row, int col, int num)
{
    // check row
    for (int j = 0; j < 9; j++)
    {
        if (grid[row][j] == num)
            return false;
    }

    // check column
    for (int i = 0; i < 9; i++)
    {
        if (grid[i][col] == num)
            return false;
    }

    // check 3x3 box
    int startRow = (row / 3) * 3;
    int startCol = (col / 3) * 3;

    for (int i = startRow; i < startRow + 3; i++)
    {
        for (int j = startCol; j < startCol + 3; j++)
        {
            if (grid[i][j] == num)
                return false;
        }
    }

    return true;
}

// backtracking function to solve the puzzle
bool solve()
{
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            // find an empty cell (0 means empty)
            if (grid[i][j] == 0)
            {
                // try numbers 1 to 9
                for (int num = 1; num <= 9; num++)
                {
                    if (isValid(i, j, num))
                    {
                        grid[i][j] = num;

                        // recursively try to solve rest
                        if (solve())
                            return true;

                        // if it didn't work, undo and try next
                        grid[i][j] = 0;
                    }
                }

                // no number worked, go back
                return false;
            }
        }
    }

    // no empty cell found, puzzle is solved
    return true;
}

// save solved grid to file
void saveToFile()
{
    ofstream file("sudoku_result.txt");

    if (!file)
    {
        cout << "Could not save to file." << endl;
        return;
    }

    file << "Solved Sudoku:" << endl;
    file << "-------------------------" << endl;

    for (int i = 0; i < 9; i++)
    {
        file << "| ";
        for (int j = 0; j < 9; j++)
        {
            file << grid[i][j] << " ";
            if ((j + 1) % 3 == 0)
                file << "| ";
        }
        file << endl;
        if ((i + 1) % 3 == 0)
            file << "-------------------------" << endl;
    }

    file.close();
    cout << "Result saved to sudoku_result.txt" << endl;
}

int main()
{
    cout << "==============================" << endl;
    cout << "        Sudoku Solver         " << endl;
    cout << "==============================" << endl;

    cout << "\nEnter the sudoku grid row by row." << endl;
    cout << "Use 0 for empty cells." << endl;
    cout << "Enter 9 numbers per row separated by spaces.\n" << endl;

    for (int i = 0; i < 9; i++)
    {
        cout << "Row " << i + 1 << ": ";
        for (int j = 0; j < 9; j++)
        {
            cin >> grid[i][j];
        }
    }

    cout << "\nYour Sudoku:" << endl;
    printGrid();

    cout << "\nSolving..." << endl;

    if (solve())
    {
        cout << "\nSolved Successfully!" << endl;
        printGrid();
        saveToFile();
    }
    else
    {
        cout << "This sudoku has no solution." << endl;
    }

    return 0;
}
