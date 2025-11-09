#include <iostream>
#include <vector>

int solve(int n, int k, std :: vector <int>& height){
    std :: vector <int> dp(n + 1, 0);

    for(int stair = n - 1; stair >= 1; stair--){
        int minE = INT_MAX;

        int jump = 1;
        while(jump <= k){
            int currMin = INT_MAX;
            if(stair + jump <= n){
                currMin = dp[stair + jump] + std :: abs(height[stair + jump - 1] - height[stair - 1]);
            }
            jump++;
            minE = std :: min(currMin, minE);
        }
        dp[stair] = minE;
    }
    return dp[1];
}

int main(){
    std :: vector <int> height = {30, 10, 60, 10, 60, 50};
    int n = height.size();
    int k = 5;
    std :: cout << "minimum energy required to reach the last step = " << solve(n, k, height);
    return 0;
}