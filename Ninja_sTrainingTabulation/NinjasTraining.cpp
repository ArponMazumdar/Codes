#include <iostream>
#include <vector>

int maxScore(std :: vector <std :: vector <int>>& points){
    int n = points.size();
    std :: vector <std :: vector <int>> dp(n, std :: vector <int>(3, -1));

    int score = INT_MIN;
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            if(i != j){
                score = std :: max(score, points[n - 1][j]);
            }
        }
        dp[n - 1][i] = score;
        score = INT_MIN;
    }

    score = 0;
    int max = INT_MIN;
    for(int i = n - 2; i >= 0; i--){
        for(int j = 0; j < 3; j++){
            for(int k = 0; k < 3; k++){
                if(j != k){
                    score = points[i][k] + dp[i + 1][k];
                    max = std :: max(score, max);
                }
            }
            dp[i][j] = max;
            max = INT_MIN; 
        }
    }
    
    max = INT_MIN;
    for(int i = 0; i < 3; i++){
        max = std :: max(dp[0][i], max);
    }

    return max;
}

int main(){
    std :: vector <std :: vector <int>> points = {
        {3, 1, 6},
        {13, 4, 6},
        {7, 100, 8},
        {2, 9, 67},
        {14, 1, 12},
    };
    int len = points.size();
    std :: cout <<"maximum point ninja can score = " << maxScore(points);
    return 0;
}