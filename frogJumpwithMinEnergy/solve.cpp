#include <iostream>
#include <vector>

//my solution
int minimumEnergyJump(int n, std :: vector <int> &height, std :: vector <int> &dp, int i = 1){
    if(i == n){
        return 0;
    }

    if(dp[i] != -1){
        return dp[i];
    }

    int singleJump = minimumEnergyJump(n, height, dp, i + 1) + std :: abs(height[i] - height[i - 1]);
    int doubleJump = (i <= n - 2) ? minimumEnergyJump(n, height, dp, i + 2) + std :: abs(height[i + 1] - height[i - 1]) : INT_MAX;
    dp[i] = std :: min(singleJump, doubleJump);
    return dp[i];
}


//solution on the YouTube Channel
int solve(int ind, std :: vector<int>& height, std :: vector<int>& dp){
    if(ind==0) return 0;
    if(dp[ind]!=-1) return dp[ind];
    int jumpTwo = INT_MAX;
    int jumpOne= solve(ind-1, height,dp)+ std :: abs(height[ind]-height[ind-1]);
    if(ind>1)
        jumpTwo = solve(ind-2, height,dp)+ std :: abs(height[ind]-height[ind-2]);
    
    return dp[ind]=std :: min(jumpOne, jumpTwo);
}

int main(){
    int n = 6;
    std :: vector <int> height = {30, 10, 60, 10, 60, 50};
    std :: vector <int> dp(n + 1, -1);

    std :: cout <<"minimum cost to reach " << n << " step = " << minimumEnergyJump(n, height, dp);
    dp.assign(n + 1, -1);
    std :: cout << "\nminimum cost to reach " << n << " step = " << solve(n-1, height, dp);
    return 0;
}