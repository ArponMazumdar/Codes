#include <iostream>
#include <vector>

int countSubSet(std :: vector <int> &nums, std :: vector <std :: vector <int>> &dp, int &n, int target, int i = 0){
    if(target == 0){
        return 1;
    }
    
    if(i == n - 1){
        return dp[i][target] = (target == nums[i]) ? 1 : 0;
    }

    if(i >= n && target != 0){
        return 0;
    }

    if(dp[i][target] != -1){
        return dp[i][target];
    }

    int count = 0;
    for(int j = i; j < n; j++){
        if(target >= nums[j]){
            count += countSubSet(nums, dp, n, target - nums[j], j + 1);
        }
    }
    return dp[i][target] = count;
}

int count_subset(std :: vector <int> &nums, int &target){
    int n = nums.size();
    std :: vector <std :: vector <int>> dp(n, std :: vector <int>(target + 1, 0));

    for(int i = 0; i < n; i++){
        dp[i][0] = 1;
    }

    dp[n - 1][nums[n - 1]] = 1;

    for(int i = n - 2; i >= 0; i--){
        for(int curr_tar = 1; curr_tar <= target; curr_tar++){
            for(int j = i; j < n; j++){
                if(j == n - 1){
                    dp[i][curr_tar] += dp[n - 1][curr_tar];
                    continue;
                }
                if(curr_tar >= nums[j]){
                    dp[i][curr_tar] += dp[j + 1][curr_tar - nums[j]];
                    continue;
                }
            }
        }
    }
    return dp[0][target];
}

int countSubsets(std :: vector <int> &nums, std :: vector <std :: vector <int>> &dp, int &n, int target, int i = 0){
    if(target == 0){
        return 1;
    }

    if(i >= n && target != 0){
        return 0;
    }
    
    if(i == n - 1){
        return dp[i][target] = (nums[i] == target) ? 1 : 0;
    }

    int count = 0;
    for(int j = i; j < n; j++){
        if(target >= nums[j]){
            if(dp[j][target] != -1){
                count += dp[j][target];
                continue;
            }
            else{
                dp[j][target] = countSubsets(nums, dp, n, target - nums[j], j + 1);
                count += dp[j][target];
            }
        }
    }
    return count;
}

int countSS(std :: vector <int> &nums, std :: vector <std :: vector <int>> &dp, int &n, int target, int i = 0){
    if(target == 0){
        return 1;
    }

    if(i >= n && target != 0){
        return 0;
    }
    
    if(i == n - 1){
        if(nums[i] == target){
            return dp[i][0] = 1;
        }
        return 0;
    }

    int count = 0;
    for(int j = i; j < n; j++){
        if(target >= nums[j]){
            if(dp[j][target - nums[j]] == -1){
                dp[j][target - nums[j]] = countSS(nums, dp, n, target - nums[j], j + 1);
                count += dp[j][target - nums[j]];
            }
            else{
                count += dp[j][target - nums[j]];
            }
        }
    }
    return count;
}

int count_SubSets(std :: vector <int> &nums, int &target){
    int n = nums.size();
    std :: vector <int> dp(target + 1, 0);
    dp[nums[n - 1]] = 1;
    dp[0] = 1;

    for(int i = n - 2; i >= 0; i--){
        for(int j = target; j >= nums[i]; j--){
            dp[j] = dp[j] + dp[j - nums[i]];
        }
    }
    return dp[target];
}

int count_subsets(std :: vector <int> &nums, int &target){
    int n = nums.size();
    std :: vector <std :: vector <int>> dp(n, std ::  vector <int>(target + 1, 0));

    dp[n - 1][nums[n - 1]] = 1;

    for(int i = 0; i < n; i++){
        dp[i][0] = 1;
    }

    for(int i = n - 2; i >= 0; i--){
        for(int j = 1; j <= target; j++){
            dp[i][j] = dp[i + 1][j] + ((j >= nums[i]) ? dp[i + 1][j - nums[i]] : 0);
        }
    }

    return dp[0][target];
}

int main(){
    std :: vector <int> nums = {1, 2, 2, 4, 3, 5, 7, 11, 3, 4, 9, 2, 1, 1, 7, 4, 5, 8, 10, 1, 9};
    int target = 50;
    int n = nums.size();
    std :: vector <std :: vector <int>> dp(n, std :: vector <int>(target + 1, -1));
    int subsetCount_1 = countSubSet(nums, dp, n, target);
    dp.assign(n, std :: vector <int>(target + 1, -1));
    int subsetCount_2 = countSubsets(nums, dp, n, target);
    dp.assign(n, std :: vector <int>(target + 1, -1));
    int subsetCount_3 = countSS(nums, dp, n, target);
    int subsetCount_4 = count_subsets(nums, target);
    int subsetCount_6 = count_subset(nums, target);
    int subsetCount_5 = count_SubSets(nums, target);
    std :: cout << subsetCount_1 << std :: endl;
    std :: cout << subsetCount_2 << std :: endl;
    std :: cout << subsetCount_3 << std :: endl;
    std :: cout << subsetCount_4 << std :: endl;
    std :: cout << subsetCount_5 << std :: endl;
    std :: cout << subsetCount_6 << std :: endl;
    return 0;
}