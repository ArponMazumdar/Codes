#include <iostream>
#include <vector>

int minPathSum(std :: vector <std :: vector < int >> &triangle, std :: vector <std :: vector < int >> &dp, int &n, int i = 0, int j = 0){
    if(i >= n){
        return 0;
    }

    if(j > i){
        return 0;
    }

    if(dp[i][j] != -1){
        return dp[i][j];
    }

    int downSum = triangle[i][j] +  minPathSum(triangle, dp, n, i + 1, j);
    int diagonalSum = triangle[i][j] + minPathSum(triangle, dp, n, i + 1, j + 1);
    dp[i][j] = std :: min(downSum, diagonalSum);
    return dp[i][j];
}

int minPathSumTabulation(std :: vector <std :: vector < int >> &triangle){
    int n = triangle.size();
    std :: vector <std :: vector < int >> dp(n, std :: vector < int >(n, 0));

    for(int i = 0; i < n; i++){
        dp[n - 1][i] = triangle[n - 1][i];
    }

    for(int i = n - 2; i >= 0; i--){
        for(int j = 0; j <= i; j++){
            int downSum = triangle[i][j] + dp[i + 1][j];
            int diagonalSum = triangle[i][j] + dp[i + 1][j + 1];

            dp[i][j] = std :: min(downSum, diagonalSum);
        }
    }
    return dp[0][0];
}

int minPathSumTabII(std :: vector <std :: vector < int >> &triangle){
    int n = triangle.size();
    std :: vector < int > dp = triangle[n - 1];

    for(int i = n - 2; i >= 0; i--){
        for(int j = 0; j <= i; j++){
            dp[j] = triangle[i][j] + std :: min(dp[j], dp[j + 1]);
        }
    }
    return dp[0];
}

int main(){
    std :: vector <std :: vector < int >> triangle = {
        {1},
        {2, 3},
        {4, 5, 1},
        {7, 1, 9, 4},
        {6, 11, 3, 1, 8},
        {10, 1, 5, 8, 11, 3},
    };
    int n = triangle.size();
    std :: vector <std :: vector < int >> dp(n, std :: vector < int >(n, -1));
    std :: cout <<"minimum path sum using memoization = " << minPathSum(triangle, dp, n) << std :: endl;
    std :: cout <<"minimum path sum using 2D tabulation = " << minPathSumTabulation(triangle) << std :: endl;
    std :: cout <<"minimum path sum using 1D tabulation = " << minPathSumTabII(triangle) << std :: endl;
    return 0;
}