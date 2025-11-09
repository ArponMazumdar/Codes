#include <iostream>
#include <vector>

int CountUniquePath(std :: vector <std :: vector <int>> &dp, std :: vector <std :: vector <int>> &grid, int &m, int&n, int i = 0, int j = 0){
    if(i >= m || j >= n){
        return 0;
    }
    
    if(grid[i][j] == 1){
        return dp[i][j] = 0;
    }

    if(i == m - 1 && j == n - 1){
        return 1;
    }

    if(dp[i][j] != -1){
        return dp[i][j];
    }

    dp[i][j] = CountUniquePath(dp, grid, m, n, i, j + 1) + CountUniquePath(dp, grid, m, n, i + 1, j);
    return dp[i][j];
}

int CountPaths(std :: vector <std :: vector <int>> &grid){
    int m = grid.size();
    int n = grid[m - 1].size();
    std :: vector <int> dp(n, 0);
    dp[n - 1] = 1;

    for(int i = m - 1; i >= 0; i--){
        for(int j = n - 1; j >= 0; j--){
            if(grid[i][j] != 1){
                dp[j] = dp[j] + ((j + 1 < n) ? dp[j + 1] : 0);
            }
            else{
                dp[j] = 0;
            }
        }
    }
    return dp[0];
}

int main(){
    std :: vector <std :: vector < int >> grid = {{0, 0, 0}, {0, 1, 0}, {0, 0, 0}}; 
    int m = grid.size();
    int n = grid[0].size();
    std :: vector < std :: vector <int> > dp(m, std :: vector <int>(n, -1));
    int ans_1 = CountUniquePath(dp, grid, m, n);
    int ans_2 = CountPaths(grid);
    std :: cout <<"Unique Path = " << ans_1 << std :: endl << ans_2 << std :: endl;
    return 0;
}