#include <iostream>
#include <vector>

int countWays(std :: vector <int> &coins, std :: vector <std :: vector <int>> &dp, int &n, int amount, int i = 0){
    if(amount == 0){
        return 1;
    }

    if(i == n - 1){
        if(amount % coins[i] == 0){
            return 1;
        }
        return 0;
    }

    if(dp[i][amount] != -1){
        return dp[i][amount];
    }

    int count = 0;
    for(int j = i; j < n; j++){
        if(amount >= coins[j]){
            count += countWays(coins, dp, n, amount - coins[j], j);
        }
    }

    return dp[i][amount] = count;
}

int countCombination(std :: vector <int> &coins, int amount){
    int n = coins.size();
    std :: vector <std :: vector <int>> dp(n, std :: vector <int>(amount + 1, 0));

    for(int i = 0; i < n; i++){
        dp[i][0] = 1;
    }

    for(int i = 1; i <= amount; i++){
        if(i % coins[n - 1] == 0){
            dp[n - 1][i] = 1;
        }
    }

    int count = 0;
    for(int index = n - 2; index >= 0; index--){
        for(int j = 1; j <= amount; j++){
            for(int i = index; i < n; i++){
                if(j >= coins[i]){
                    count += dp[i][j - coins[i]];
                }
            }
            dp[index][j] = count;
            count = 0;
        }
    }
    return dp[0][amount];
}

int count_combination(std :: vector <int> &coins, int &amount){
    int n = coins.size();
    std :: vector <int> dp(amount + 1, 0);
    dp[0] = 1;
    
    for(int i = 1; i <= amount; i++){
        if(i % coins[n - 1] == 0){
            dp[i] = 1;
        }
    }

    for(int i = n - 2; i >= 0; i--){
        for(int j = coins[i]; j <= amount; j++){
            if(j >= coins[i]){
                dp[j] += dp[j - coins[i]];
            }
        }
    }
    return dp[amount];
}

int count_Combination(std :: vector <int> &coins, std :: vector <std :: vector <int>> &dp, int &n, int amount, int i = 0){
    if(amount == 0){
        return 1;
    }

    if(i == n - 1){
        if(amount % coins[i] == 0){
            return 1;
        }
        return 0;
    }

    if(dp[i][amount] != -1){
        return dp[i][amount];
    }

    int addCoin = 0;
    if(coins[i] <= amount){
        addCoin = count_Combination(coins, dp, n, amount - coins[i], i);
    }

    int not_addCoin = count_Combination(coins, dp, n, amount, i + 1);

    return dp[i][amount] = addCoin + not_addCoin;
}

int countCoinCombination(std :: vector <int> &coins, int amount){
    int n = coins.size();
    std :: vector <std :: vector <int>> dp(n, std :: vector <int>(amount + 1, 0));

    for(int i = 0; i < n; i++){
        dp[i][0] = 1;
    }

    for(int i = 1; i <= amount; i++){
        if(i % coins[n - 1] == 0){
            dp[n - 1][i] = 1;
        }
    }

    for(int i = n - 2; i >= 0; i--){
        for(int j = 1; j <= amount; j++){
            int addCoin = (coins[i] <= j) ? dp[i][j - coins[i]] : 0;
            int not_addCoin = dp[i + 1][j];
            dp[i][j] = addCoin + not_addCoin;
        }
    }

    return dp[0][amount];
}

int count_coin_combination(std :: vector <int> &coins, int &amount){
    int n = coins.size();
    std :: vector <int> dp(amount + 1, 0);
    std :: vector <int> curr(amount + 1, 0);

    dp[0] = 1;
    for(int i = 1; i <= amount; i++){
        if(i % coins[n - 1] == 0){
            dp[i] = 1;
        }
    }

    for(int i = n - 2; i >= 0; i--){
        for(int j = 0; j <= amount; j++){
            curr[j] = dp[j] + (j >= coins[i] ? curr[j - coins[i]] : 0);
        }
        dp = curr;
    }
    return dp[amount];
}

int main(){
    int amount = 11;
    std :: vector <int> coins = {1, 2, 3, 4, 10, 5, 2, 7, 11};
    int n = coins.size();
    std :: vector <std :: vector <int>> dp(n, std :: vector <int>(amount + 1, -1));
    int ans = countWays(coins, dp, n, amount);
    int ans_1 = countCombination(coins, amount);
    dp.assign(n, std :: vector<int>(amount + 1, -1));
    int ans_2 = count_Combination(coins, dp, n, amount);
    int ans_3 = countCoinCombination(coins, amount);
    int ans_4 = count_combination(coins, amount);
    int ans_5 = count_coin_combination(coins, amount);
    std :: cout <<"number of ways to make amount: "<< std :: endl << ans << std :: endl << ans_1 << std :: endl << ans_2 << std :: endl << ans_3 << std :: endl << ans_4 << std :: endl << ans_5 << std :: endl;
    return 0;
}