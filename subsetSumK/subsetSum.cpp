#include <iostream>
#include <vector>

bool isSubsetSumToK(std :: vector <int> &nums, std :: vector <std :: vector <int>> &dp, int &n, int k, int i = 0){
    if(k == 0){
        return true;
    }
    if(i >= n){
        return false;
    }
    if(dp[i][k] != -1){
        return dp[i][k];
    }
    if(i == n - 1){
        return (nums[i] == k);
    }

    bool canSolve = false;
    for(int j = i; j < n - 1; j++){
        if(k >= nums[j]){
            canSolve = canSolve || isSubsetSumToK(nums, dp, n, k - nums[j], j + 1);
        }
    }
    return dp[i][k] = canSolve;
}

bool isPossibleSum(std :: vector <int> &nums, int k){
    int n = nums.size();
    std :: vector <std :: vector <bool>> dp(n, std :: vector <bool>(k + 1, false));

    for(int i = 0; i < n; i++){
        dp[i][0] = true;
    }

    dp[n - 1][nums[n - 1]] = true;

    for(int i = n - 2; i >= 0; i--){
        for(int j = 1; j <= k; j++){
            if(j >= nums[i]){
                dp[i][j] = dp[i + 1][j] || dp[i + 1][j - nums[i]];
            }
        }
    }
    return dp[0][k];
}

int main(){
    std :: vector <int> nums = {1, 7, 2, 5};
    int k = 4;
    int n = nums.size();
    std :: vector <std :: vector <int>> dp(n, std :: vector <int> (k + 1, -1));
    if(isPossibleSum(nums, k)){
        std :: cout <<"subset sum to "<< k <<" is possible " << std :: endl;
    }
    else{
        std :: cout <<"sum is not possible" << std :: endl;
    }

    return 0;
}