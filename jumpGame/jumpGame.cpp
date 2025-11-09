#include <iostream>
#include <vector>

//given an array of int which represents the maximum jump can be made from the current index. Greedy will work here...

bool CanJump(std :: vector <int> &nums, std :: vector <int> &dp, int &n, int i = 0){
    if(i == n - 1){
        return true;
    }

    if(i >= n){
        return false;
    }

    if(dp[i] != -1){
        return dp[i];
    }

    int maxJump = nums[i];
    bool isValidJump = false;
    for(int j = 1; j <= maxJump; j++){
        isValidJump = isValidJump || CanJump(nums, dp, n, i + j);
    }

    return dp[i] = isValidJump;
}

bool can_Jump(std :: vector <int> &nums){
    int n = nums.size();
    std :: vector <bool> dp(n, false);

    dp[n - 1] = true;

    for(int i = n - 2; i >= 0; i--){
        bool canJump = false;
        for(int j = 1; j <= nums[i]; j++){
            canJump = canJump || ((i + j < n) ? dp[i + j] : false);
        }
        dp[i] = canJump;
    }
    return dp[0];
}

bool can_jump(std :: vector <int> &nums){
    int maxJump = 0;
    int n = nums.size();

    for(int i = 0; i < n; i++){
        if(i > maxJump) return false;
        maxJump = std :: max(maxJump, i + nums[i]);
        if(maxJump >= n - 1) return true;
    }

    return true;
}

int main(){
    std :: vector <int> nums = {2, 0, 1, 0, 0};
    int n = nums.size();
    std :: vector <int> dp(n, -1);
    bool ans = can_Jump(nums);

    if(ans){
        std :: cout <<"successfully reached last index" << std :: endl;
    }
    else{
        std :: cout <<"failed to reach last index" << std :: endl;
    }
    return 0;
}