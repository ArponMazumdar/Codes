#include <iostream>
#include <vector>

int maximumScore(std :: vector <std :: vector <int>>& points, std :: vector <std :: vector <int>>& dp, int& n, int i = 0, int task = -1){
    if(i == n - 1){
        int max = INT_MIN;
        for(int j = 0; j <= 2; j++){
            if(j != task){
                max = std :: max(max, points[i][j]);
            }
        }
        return max;
    }

    if( task != -1 && dp[i][task] != -1){
        return dp[i][task];
    }

    int maxScore = INT_MIN;
    int score = 0;
    for(int j = 0; j <= 2; j++){
        if(j != task){
            score = points[i][j] + maximumScore(points, dp, n, i + 1, j);
        }
        maxScore = std :: max(score, maxScore);
    }

    if(task == -1){
        return dp[0][0] = maxScore;
    }
    return dp[i][task] = maxScore;
}

int main(){
    std :: vector <std :: vector <int>> points = {
        {3, 1, 6},
        {13, 4, 6},
        {7, 100, 8},
        {2, 9, 67},
        {14, 1, 12},
        {23, 88, 11},
        {51, 90, 43},
        {18, 31, 54},
    };
    int len = points.size();
    std :: vector <std :: vector <int>> dp(len, std :: vector <int> (3, -1));
    std :: cout <<"maximum point ninja can score = " << maximumScore(points, dp, len);
    return 0;
}