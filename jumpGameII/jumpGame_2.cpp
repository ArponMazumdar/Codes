#include <iostream>
#include <vector>

int minJump(std :: vector <int> &nums, std :: vector <int> &dp, int &n, int i = 0){
    if(i == n - 1){
        return dp[i] = 0;
    }

    if(i >= n){
        return 1e9;
    }

    if(dp[i] != -1){
        return dp[i];
    }

    int min_jump = 1e9;
    int curr_jump = 0;
    for(int j = 1; j <= nums[i]; j++){
        curr_jump = 1 + minJump(nums, dp, n, i + j);
        min_jump = std :: min(min_jump, curr_jump);
    }

    return dp[i] = min_jump;
}

int minimumJump(std :: vector <int> &nums){
    int n = nums.size();
    std :: vector <int> dp(n, 0);
    dp[n - 1] = 0;

    for(int i = n - 2; i >= 0; i--){
        int curr_jump = 0;
        int min_jump = 1e9;
        for(int j = 1; j <= nums[i]; j++){
            if(i + j < n){
                curr_jump = 1 + dp[i + j];
                min_jump = std :: min(curr_jump, min_jump);
            }
        }
        dp[i] = min_jump;
    }
    return dp[0];
}

int main(){
    std :: vector <int> nums = {2, 3, 1, 1, 4, 2, 5, 1, 1, 3, 8, 1, 2, 1, 1, 1, 2, 1, 4, 2};
    int n = nums.size();
    std :: vector <int> dp(n, -1);
    int ans = minJump(nums, dp, n);
    int ans_1 = minimumJump(nums);
    std :: cout << ans << std :: endl << ans_1 << std :: endl;
    return 0;
}