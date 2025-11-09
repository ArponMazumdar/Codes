#include <iostream>
#include <vector>

int maximumSum(std :: vector <std :: vector < int >> &matrix, std :: vector <std :: vector < int >> &dp, int &m, int &n, int i = 0, int j = 0){
    if(i == m - 1){
        return matrix[i][j];
    }

    if(dp[i][j] != -1){
        return dp[i][j];
    }

    int downSum = matrix[i][j] +  maximumSum(matrix, dp, m, n, i + 1, j);
    int rightDiaSum = (j <= n - 2) ? matrix[i][j] + maximumSum(matrix, dp, m, n, i + 1, j + 1) : INT_MIN;
    int leftDiaSum = (j >= 1) ? matrix[i][j] + maximumSum(matrix, dp, m, n, i + 1, j - 1) : INT_MIN;

    int max = std :: max(downSum, rightDiaSum);
    return dp[i][j] = std :: max(max, leftDiaSum);
}

int main(){
    std :: vector <std :: vector < int >> matrix = {
        {1  , 2, 10, 4},
        {100, 3, 2 , 1},
        {1  , 1, 20, 2},
        {1  , 2, 2 , 1},
    };

    int m = matrix.size();
    int n = matrix[0].size();
    std :: vector <std :: vector < int >> dp(m, std :: vector < int >(n, -1));
    int sum = INT_MIN;
    for(int j = 0; j < n; j++){
        sum = std :: max(sum, maximumSum(matrix, dp, m, n, 0, j));
    }
    std :: cout <<"maximum falling sum = " << sum << std :: endl;
    return 0;
}