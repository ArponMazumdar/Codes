#include <iostream>
#include <vector>

int CountUniquePath(int &m, int &n, std :: vector <std :: vector < int >> &dp, int i = 0, int j = 0){
    if(i == m - 1 && j == n - 1){
        return 1;
    }

    if(i >= m || j >= n){
        return 0;
    }

    if(dp[i][j] != -1){
        return dp[i][j];
    }

    int right = CountUniquePath(m, n, dp, i, j + 1);
    int down = CountUniquePath(m, n, dp, i + 1, j);

    dp[i][j] = right + down;
    return dp[i][j];
}

int countUniquePaths(int &m, int &n){
    std :: vector <std :: vector <int>> dp(m, std :: vector <int>(n, 0));

    for(int i = 0; i < n; i++){
        dp[m - 1][i] = 1;
    }

    for(int i = 0; i < m; i++){
        dp[i][n - 1] = 1;
    }

    for(int i = m - 2; i >= 0; i--){
        for(int j = n - 2; j >= 0; j--){
            dp[i][j] = dp[i + 1][j] + dp[i][j + 1];
        }
    }
    return dp[0][0];
}

int count_uniquePaths(int &m, int &n){
    std :: vector <int> dp(n, 1);

    for(int i = m - 2; i >= 0; i--){
        for(int j = n - 2; j >= 0; j--){
            dp[j] = dp[j] + dp[j + 1];
        }
    }
    return dp[0];
}

int main(){
    int m = 9;
    int n = 9;
    std :: vector <std :: vector < int >> dp(m, std :: vector < int >(n, -1));
    std :: cout <<"Total unique paths = " << CountUniquePath(m, n, dp) << std :: endl;
    int paths = count_uniquePaths(m, n);
    std :: cout <<"Total unique paths = " << paths << std :: endl;
    return 0;
}