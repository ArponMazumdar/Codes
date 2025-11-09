#include <iostream>
#include <vector>

int minimumTotalEnergy(int n, int k, std :: vector <int>& height, std :: vector <int>& dp, int i = 1){
    if(i == n){
        return 0;
    }

    if(dp[i] != -1){
        return dp[i];
    }

    int minE = INT_MAX;
    for(int jumps = 1; jumps <= k; jumps++){
        if(i + jumps <= n){
            int currentE = std :: abs(height[i + jumps - 1] - height[i - 1]) + minimumTotalEnergy(n, k, height, dp, i + jumps);
            minE = std :: min(minE, currentE);
        }
    }

    return dp[i] = minE;
}

int main(){
    int n = 5, k = 3;
    std :: vector <int> height = {10, 30, 40, 50, 20};
    std :: vector <int> dp(n + 1, -1);

    std :: cout << "minimum energy required to reach the last step = " << minimumTotalEnergy(n, k, height, dp);
    return 0;
}