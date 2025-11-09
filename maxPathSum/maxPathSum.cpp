#include <iostream>
#include <vector>

int maxPathSum(std :: vector <std :: vector < int >> &grid, std :: vector <std :: vector < int >> &dp, int &m, int &n, int i = 0, int j = 0){
    if(i == m - 1 && j == n - 1){
        return grid[i][j];
    }
    if(dp[i][j] != -1){
        return dp[i][j];
    }

    int downSum = (i <= m - 2) ? grid[i][j] + maxPathSum(grid, dp, m, n, i + 1, j) : INT_MIN;
    int rightSum = (j <= n - 2) ? grid[i][j] + maxPathSum(grid, dp, m, n, i, j + 1) : INT_MIN;
    
    dp[i][j] = std :: max(downSum, rightSum);
    return dp[i][j];
}

int main(){
    std :: vector <std :: vector <int>> grid = {
        {2, 7, 6, 4},
        {9, 5, 11, 4},
        {4, 3, 8, 9},
        {5, 9, 11, 4},
        {8, 7, 1, 5},
        {6, 2, 13, 9},
    };
    int m = grid.size();
    int n = grid[0].size();
    std :: vector <std :: vector <int>> dp(m, std :: vector <int>(n, -1));
    std :: cout << "maximum sum = " << maxPathSum(grid, dp, m, n);
    return 0;
}