#include <iostream>
#include <vector>

int maximumSum(std :: vector <int>& nums){
    int n = nums.size();
    std :: vector <int> dp(n, -1);

    dp[n - 1] = nums[n - 1];

    for(int i = n - 2; i >= 0; i--){
        int count = nums[i] + ((i + 2 >= n) ? 0 : dp[i + 2]);
        int notCount = dp[i + 1];
        
        dp[i] = std :: max(count, notCount);
    }
    return dp[0];
}

int maxSum(std :: vector <int>& nums){
    int n = nums.size();
    std :: vector <int> dp(n, -1);

    dp[n - 1] = nums[n - 1];

    int max = INT_MIN;
    int sum = 0;
    for(int i = n - 2; i >= 0; i--){
        for(int j = i; j < n; j++){
            if(dp[j] != -1){
                sum += dp[j];
            }
            else{
                sum = nums[j] + ((j + 2 >= n) ? 0 : dp[j + 2]);
            }
            max = std :: max(sum, max);
            sum = 0;
        }
        dp[i] = max;
        sum = 0;
        max = INT_MIN;
    }
    return dp[0];
}

int maxSumSpaceOptimized(std :: vector <int>& nums){
    int n = nums.size();
    int prev = 0, curr = nums[n - 1];
    for(int i = n - 2; i >= 0; i--){
        int count = nums[i] + ((i + 2 >= n) ? 0 : prev);
        int notCount = curr;
        
        int temp = curr;
        curr = std :: max(count, notCount);
        prev = temp;
    }
    return curr;
}

int main(){
    std :: vector <int> nums = {1, 2, 3, 8, 4};
    std :: cout <<"maximum sum = " << maximumSum(nums) << std :: endl;
    std :: cout <<"maximum sum = " << maxSum(nums) << std :: endl;
    std :: cout <<"maximum sum (space optimized) = " << maxSumSpaceOptimized(nums) << std :: endl;
    return 0;
}