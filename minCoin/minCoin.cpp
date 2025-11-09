#include <iostream>
#include <vector>

int countMinCoin(std :: vector <int> &coin, std :: vector <std :: vector <int>> &dp, int &n, int target, int i = 0){
    if(target == 0){
        return 0;
    }

    if(i == n - 1){
        if(target % coin[i] == 0) return target / coin[i];
        else return 1e9;
    }

    if(dp[i][target] != -1){
        return dp[i][target];
    }

    int countCoin = 0;
    int minCoin = 1e9;
    for(int j = i; j < n; j++){
        if(target >= coin[j]){
            countCoin = 1 + countMinCoin(coin, dp, n, target - coin[j], j);
            minCoin = std :: min(countCoin, minCoin);
        }
    }

    return dp[i][target] = minCoin;
}

int minCoin(std :: vector <int> &coin, int &target){
    int n = coin.size();
    std :: vector <std :: vector <int>> dp(n, std :: vector <int> (target + 1, 0));

    for(int i = 1; i <= target; i++){
        if(i % coin[n - 1] == 0){
            dp[n - 1][i] = i / coin[n - 1];
        }
        else{
            dp[n - 1][i] = 1e9;
        }
    }

    int curr_min = 1e9;
    int coinCount = 0;
    for(int index = n - 2; index >= 0; index--){
        for(int j = 1; j <= target; j++){
            for(int i = index; i < n; i++){
                if(j >= coin[i]){
                    coinCount = 1 + dp[i][j - coin[i]];
                    curr_min = std :: min(coinCount, curr_min);
                }
            }
            dp[index][j] = curr_min;
            curr_min = 1e9;
        }
        coinCount = 0;
    }
    return dp[0][target];
}

int main(){
    std :: vector <int> coin = {1, 5, 3, 6, 11, 7, 1, 1, 8, 21, 14, 2, 5};
    int target = 5641;
    int n = coin.size();
    std :: vector <std :: vector <int>> dp(n, std :: vector <int> (target + 1, -1));
    int ans = countMinCoin(coin, dp, n, target);
    int ans_1 = minCoin(coin, target);
    std :: cout <<"minimum coin to fill target: " << std :: endl << ans << std :: endl << ans_1; 
    return 0;
}