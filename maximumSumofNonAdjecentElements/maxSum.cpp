#include <iostream>
#include <vector>

int maxSum(int& n, std :: vector <int> &num, std :: vector <int>& dp, int i = 0){
    if(i >= n){
        return 0;
    }
    if(i == n - 1){
        return num[i];
    }
    if(dp[i] != -1){
        return dp[i];
    }

    int addingElement = num[i] + maxSum(n, num, dp, i + 2); //if you are adding i-th element, you need to skip the adjecent(i + 1)-th element. 
    int notAddingElement = maxSum(n, num, dp, i + 1); //if you are not taking i-th element, you can add i + 1 th element.

    dp[i] = std :: max(addingElement, notAddingElement);
    return dp[i];
}

int maxSumTabulation(std :: vector < int > &nums){
    int n = nums.size();
    std :: vector < int > dp(n, 0);

    dp[n - 1] = nums[n - 1];
    for(int i = n - 2; i >= 0; i--){
        int count_i = nums[i] + ((i + 2 >= n) ? 0 : dp[i + 2]);
        dp[i] = std :: max(count_i, dp[i + 1]);
    }
    return dp[0];
}

int maximumSum(std :: vector <int> & num, std :: vector <int>& dp, int& len, int n = 0){
    if(n >= len){
        return 0;
    }

    if(n == len - 1){
        return num[n];
    }

    if(dp[n] != 0){
        return dp[n];
    }

    int maximum = INT_MIN;
    int ans = 0;
    for(int i = n; i < len; i++){
        ans = (dp[i] != 0) ? dp[i] : num[i] + maximumSum(num, dp, len, i + 2);
        maximum = std :: max(maximum, ans);
        ans = 0;
    }
    return dp[n] = maximum;
}

int maximumSumTabulation(std :: vector <int> &nums){
    int len = nums.size();
    std :: vector <int> dp(len, 0);
    dp[len - 1] = nums[len - 1];
    dp[len - 2] = nums[len - 2];

    int ans = 0;
    int maximum = INT_MIN;
    for(int i = len - 3; i >= 0; i--){
        ans = nums[i];
        for(int j = i + 2; j < len; j++){
            ans += dp[j];
            maximum = std :: max(ans, maximum);
            ans = nums[i];
        }
        dp[i] = std :: max(ans, maximum);
        ans = 0;
        maximum = INT_MIN;
    }
    return std :: max(dp[0], dp[1]);
}

int maxSum(std :: vector <int> &nums){
    int n = nums.size();
    std :: vector <int> dp(n, 0);
    dp[n - 1] = nums[n - 1];

    int curr_Sum = 0;
    int curr_Max = INT_MIN;
    for(int i = n - 2; i >= 0; i--){
        for(int j = i; j < n; j++){
            curr_Sum = nums[j];
            curr_Sum += (j + 2 >= n) ? 0 : dp[j + 2];
            curr_Max = std :: max(curr_Max, curr_Sum);
        }
        dp[i] = curr_Max;
        curr_Max = INT_MIN;
    }
    return dp[0];
}

int main(){
    std :: vector <int> num = {2, 1, 4, 9, 11, 7, 12, 10, 3, 44, 99, 19};
    int n = num.size();
    std :: vector <int> dp(n, -1);
    std :: cout << "maximum sum without taking adjecent element = " << maxSum(n, num, dp) << std :: endl;
    dp.assign(n, 0);
    int max = maximumSum(num, dp, n);
    std :: cout << "maximum sum without taking adjecent element = " << max << std :: endl;
    std :: cout << "maximum sum without taking adjecent element = " << maxSumTabulation(num)  << std :: endl;
    std :: cout << "maximum sum without taking adjecent element = " << maximumSumTabulation(num)  << std :: endl;
    std :: cout << "maximum sum without taking adjecent element = " << maxSum(num) << std :: endl;
    return 0;
}