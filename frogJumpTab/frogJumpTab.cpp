#include <iostream>
#include <vector>

int minimumEnergy(int n, std :: vector <int> &heights){
    std :: vector <int> dp(n + 1, 0);

    for(int stairs = 2; stairs <= n; stairs++){
        int singleJump = dp[stairs - 1] + std :: abs(heights[stairs - 1] - heights[stairs - 2]);
        int doubleJump = (stairs > 2) ? dp[stairs - 2] + std ::  abs(heights[stairs - 1] - heights[stairs - 3]): INT_MAX;
        dp[stairs] = std :: min(singleJump, doubleJump);
    }

    return dp[n];
}

int min_Energy(std :: vector < int > &h){
    int n = h.size();
    std :: vector < int > dp(n, 0);
    dp[n - 1] = 0;
    dp[n - 2] = std :: abs(h[n - 1] - h[n - 2]);

    for(int i = n - 3; i >= 0; i--){
        int singleJump = std :: abs(h[i] - h[i + 1]) + dp[i + 1];
        int doubleJump = std :: abs(h[i] - h[i + 2]) + dp[i + 2];

        dp[i] = std :: min(singleJump, doubleJump);
    }

    return std :: min(dp[0], dp[1]);
}


int minEnergy(int n, std :: vector <int>& heights){
    std :: vector <int> dp(n + 1, 0);
    
    for(int stairs = n - 1; stairs >= 1; stairs--){
        int singleJump = dp[stairs + 1] + std :: abs(heights[stairs] - heights[stairs - 1]);
        int doubleJump = (n - stairs >= 2) ? dp[stairs + 2] + std :: abs(heights[stairs + 1] - heights[stairs - 1]) : INT_MAX;
        dp[stairs] = std :: min(singleJump, doubleJump);
    }

    return dp[1];
}

//youtubeSolution

int solve(int n, std :: vector <int> &heights){
    std :: vector <int> dp(n, 0);
    dp[0] = 0;

    for(int i = 1; i < n; i++){
        int first = dp[i - 1] + std :: abs(heights[i] - heights[i - 1]);
        int second = (i > 1) ? dp[i - 2] + std :: abs(heights[i] - heights[i - 2]) : INT_MAX;

        dp[i] = std :: min(first, second);
    }
    return dp[n - 1];
}

int main(){
    std :: vector <int> height = {30, 10, 60, 10, 60, 50, 10, 80, 45};
    int n = height.size();
    std :: cout <<"minimum energy requires to cross stairs = " << minimumEnergy(n, height) << std :: endl;
    std :: cout <<"minimum energy requires to cross stairs = " << minEnergy(n, height) << std :: endl;
    std :: cout <<"minimum energy requires to cross stairs = " << solve(n, height) << std :: endl;
    std :: cout <<"minimum energy requires to cross stairs = " << min_Energy(height) << std :: endl;
    return 0;
}