#include <iostream>
#include <vector>
#include <algorithm>

int CountPartition(std :: vector <int> &nums, std :: vector <std :: vector <int>> &dp, int &n, int target, int i = 0){
    if(target == 0){
        return 1;
    }

    if(i >= n){
        return 0;
    }
    
    if(i == n - 1){
        return dp[i][target] = (nums[i] == target) ? 1 : 0;
    }

    if(dp[i][target] != -1){
        return dp[i][target];
    }

    int count = 0;
    for(int j = i; j < n; j++){
        if(target >= nums[j]){
            count += CountPartition(nums, dp, n, target - nums[j], j + 1);
        }
    }

    return dp[i][target] = count;
}

int main(){
    std :: vector <int> nums = {1, 2, 3, 4, 5, 7, 8};
    int sum = 0;
    for(const int &i : nums){sum += i;}
    if(sum % 2 != 0){
        std :: cout <<"partition into equal sum is not possible." << std :: endl;
        return 0;
    }
    int n = nums.size();
    int target = sum / 2;
    std :: vector <std :: vector <int>> dp(n, std :: vector <int>(target + 1, -1));
    int ans = CountPartition(nums, dp, n, target);
    std :: cout <<"number of ways to make partition = " << ans << std :: endl;
    return 0;
}