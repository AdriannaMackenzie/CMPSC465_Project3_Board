/*
*File Name: proj3.cpp
*Academic Integrity Statement: I certify that, while others may have assisted me in brain storming, debugging and validating this program, the program itself is my own work. I understand that submitting code which is the work of other 
*individuals is a violation of the course Academic Integrity Policy and may result in a zero credit for the assignment, or course failure and a report to the Academic Dishonesty Board. I also understand that if I knowingly give my original 
*work to another individual that it could also result in a zero credit for the assignment, or course failure and a report to the Academic Dishonesty Board. See Academic Integrity Procedural Guidelines at: 
*https://psbehrend.psu.edu/intranet/faculty-resources/academic-integrity/academic-integrity-procedural-guidelines
*Assisted by and Assisted line numbers: N/A
*Your Name: Adrianna MacKenzie
*Your PSU user ID: ahm5412
*Course title: CMPSC465 Fall 2025
*Due Time: 11:59 PM, Sunday, September 28, 2025
*Time of Last Modification: 4:00 PM, Friday, September 26, 2025
*Description: This program reads a 2D board from 'input.txt' where each cell is either 'X' or 'O'. It captures all regions of 'O' that are completely surrounded by 'X' by flipping them to 'X'. The resulting board is printed to the console.
*/

#include <iostream>
#include <vector>
#include <fstream>
#include <queue>
#include <string>
using namespace std;

void captureRegions(vector<vector<char>>& board, int n)
{
    // If board size is 0, do nothing
    if (n == 0) return;
    
    vector<vector<bool>> visited(n, vector<bool>(n, false));
    queue<pair<int, int>> q;

    // Mark all 'O's on the border as visited
    for (int i = 0; i < n; ++i)
    {
        for (int j : {0, n-1})
        {
            if (board[i][j] == 'O' && !visited[i][j])
            {
                q.push({i, j});
                visited[i][j] = true;
            }
        }
    }
    for (int j = 0; j < n; ++j)
    {
        for (int i : {0, n-1})
        {
            if (board[i][j] == 'O' && !visited[i][j])
            {
                q.push({i, j});
                visited[i][j] = true;
            }
        }
    }
    
    // Directions for moving up, down, left, right
    int dx[] = {1, -1, 0, 0};
    int dy[] = {0, 0, 1, -1};

    // BFS to mark all 'O's connected to 'O's on the border as visited
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        for (int d = 0; d < 4; ++d)
        {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx >= 0 && nx < n && ny >= 0 && ny < n && board[nx][ny] == 'O' && !visited[nx][ny])
            {
                visited[nx][ny] = true;
                q.push({nx, ny});
            }
        }
    }

    // Flip all unvisited 'O's to 'X' (these are surrounded regions)
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            if (board[i][j] == 'O' && !visited[i][j])
            {
                board[i][j] = 'X';
            }
        }
    }
}

int main()
{
    ifstream infile("input.txt");
    if (!infile)
    {
        cerr << "Cannot open input.txt" << endl;
        return 1;
    }

    int n; // Board size
    infile >> n;
    vector<vector<char>> board(n, vector<char>(n)); // 2D board
    string line;
    getline(infile, line);
    
    // Read the board from the file
    for (int i = 0; i < n; ++i)
    {
        getline(infile, line);
        int col = 0;
        for (char c : line)
        {
            if (c == 'X' || c == 'O')
            {
                board[i][col++] = c;
            }
        }
    }

    // Process the board to capture surrounded regions
    captureRegions(board, n);

    // Output the resulting board to the console
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            cout << board[i][j];
            if (j < n-1) cout << " ";
        }
        cout << endl;
    }
    return 0;
}
