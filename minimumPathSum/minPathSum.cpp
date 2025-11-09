#include <iostream>
#include <vector>

//memoization recursion.
int minPathSum(std :: vector <std :: vector <int>>& grid, std :: vector <std :: vector <int>>& dp, int& m, int& n, int i = 0, int j = 0){
    if(i >= m || j >= n){
        return INT_MAX;
    }
    
    if(i == m - 1 &&  j == n - 1){
        return grid[i][j];
    }

    if(dp[i][j] != -1){
        return dp[i][j];
    }

    int right = INT_MAX, down = INT_MAX;
    
    right = minPathSum(grid, dp, m, n, i, j + 1);
    if(right != INT_MAX){
        right = right + grid[i][j]; 
    }
    down = minPathSum(grid, dp, m, n, i + 1, j);
    if(down != INT_MAX){
        down = down + grid[i][j];
    }

    return dp[i][j] = std :: min(right, down);
}

//tabulation approach.
int solve(std :: vector <std :: vector <int>>& grid){
    int m = grid.size();
    int n = grid[0].size();

    for(int i = 1; i < m; i++){
        grid[i][0] += grid[i - 1][0];
    }

    for(int i = 1; i < n; i++){
        grid[0][i] += grid[0][i - 1];
    }

    for(int i = 1; i < m; i++){
        for(int j = 1; j < n; j++){
            grid[i][j] += std :: min(grid[i - 1][j], grid[i][j - 1]);
        }
    }
    return grid[m - 1][n - 1];
}

int minPathSumTabulationII(std :: vector <std :: vector < int >> &grid){
    int m = grid.size();
    int n = grid[0].size();
    std :: vector < int > dp(n, 0);

    dp[n - 1] = grid[m - 1][n - 1];

    for(int i = n - 2; i >= 0; i--){
        dp[i] = grid[m - 1][i] + dp[i + 1];
    }

    for(int i = m - 2; i >= 0; i--){

        dp[n - 1] = grid[i][n - 1] + dp[n - 1];
        
        for(int j = n - 2; j >= 0; j--){
            dp[j] = grid[i][j] + std :: min(dp[j] , dp[j + 1]);
        }
    }
    
    return dp[0];
}
int main(){
    std :: vector <std :: vector <int>> grid = {
        {2, 7, 6, 11},
        {9, 5, 1, 4},
        {4, 3, 8, 9},
        {5, 9, 11, 4},
        {8, 7, 1, 5},
        {6, 2, 13, 9},
    };

    std :: vector <std :: vector <int>> temp = grid;

    int m = grid.size();
    int n = grid[0].size();

    std :: vector <std :: vector <int>> dp(m, std :: vector <int>(n, -1));
    std :: cout <<"minimum path sum = " << minPathSum(grid, dp, m, n) << std :: endl;
    std :: cout <<"minimum path sum = " << solve(grid) << std :: endl;
    grid = temp;
    std :: cout <<"minimum path sum = " << minPathSumTabulationII(grid) << std :: endl;
    return 0;
}