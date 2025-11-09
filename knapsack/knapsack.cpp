#include <iostream>
#include <vector>
#include <chrono>

int countMax(std :: vector <std :: vector <int>> &dp, std :: vector <int> &val, std :: vector <int> &wgt, int &n, int weight, int i = 0){
    if(i >= n || weight <= 0){
        return 0;
    }

    if(dp[i][weight] != -1){
        return dp[i][weight];
    }

    if(i == n - 1){
        if(weight >= wgt[i]) return val[i];

        return 0;
    }

    int max = 0, ans = 0;
    for(int j = i; j < n; j++){
        if(weight - wgt[j] >= 0){
            ans = val[j] + countMax(dp, val, wgt, n, weight - wgt[j], j + 1);
        }
        max = std :: max(max, ans);
    }

    return dp[i][weight] = max;
}

int knapSack(std :: vector <int> &val, std :: vector <int> &wgt, std :: vector <std :: vector < int >> &dp, int weight, int &n, int i = 0){
    if(i >= n || weight <= 0){
        return 0;
    }

    if(i == n - 1){
        return (wgt[i] <= weight) ? val[i] : 0;
    }

    if(dp[i][weight] != -1){
        return dp[i][weight];
    }

    int take = (wgt[i] <= weight) ? val[i] + knapSack(val, wgt, dp, weight - wgt[i], n, i + 1) : 0;
    int skip = knapSack(val, wgt, dp, weight, n, i + 1);
    return dp[i][weight] = std :: max(take, skip);
}

int knap_sack(std :: vector <int> &val, std :: vector <int> &wgt, int &maxWeight){
    int n = val.size();
    std :: vector <int> dp(maxWeight + 1, 0);
    std :: vector <int> curr = dp;

    for(int w = 1; w <= maxWeight; w++){
        if(w >= wgt[n - 1]){
            dp[w] = val[n - 1];
        }
    }

    for(int i = n - 2; i >= 0; i--){
        for(int j = 1; j <= maxWeight; j++){
            int take = (j >= wgt[i]) ? val[i] + dp[j - wgt[i]] : 0;
            int skip = dp[j];

            curr[j] = std :: max(take, skip);
        }
        dp = curr;
    }

    return dp[maxWeight];
}

int knap_sack_(std :: vector <int> &val, std :: vector <int> &wgt, int &weight){
    int n = val.size();
    std :: vector <std :: vector <int>> dp(n, std :: vector <int> (weight + 1, 0));

    for(int i = 1; i <= weight; i++){
        dp[n - 1][i] = (i >= wgt[n - 1]) ? val[n - 1] : 0;
    }

    for(int I = n - 2; I >= 0; I--){
        for(int j = 1; j <= weight; j++){
            int ans = 0, max = 0;
            for(int i = I; i < n; i++){
                if(j >= wgt[i]){
                    ans = val[i] +  ((i + 1 < n) ? dp[i + 1][j - wgt[i]] : 0);
                }
                max = std :: max(ans, max);
            }
            dp[I][j] = max;
        }
    }

    return dp[0][weight];
}

int main(){
    std :: vector <int> weight = {3, 12, 5, 10, 6, 9, 11, 8, 21, 4, 7, 1, 3, 8, 11, 9, 12};
    std :: vector <int> value = {12, 23, 11, 10, 23, 21, 17, 21, 10, 23, 33, 28, 32, 27, 23, 37, 19};
    int maxWeight = 144;
    int n = value.size();
    std :: vector <std :: vector <int>> dp(n, std :: vector <int>(maxWeight + 1, -1));

    auto s = std :: chrono :: high_resolution_clock :: now();
    int ans = countMax(dp, value, weight, n, maxWeight);
    auto e = std :: chrono :: high_resolution_clock :: now();
    std :: chrono :: duration <double> d = e - s;

    dp.assign(n, std :: vector <int>(maxWeight + 1, -1));
    auto s_1 = std :: chrono :: high_resolution_clock :: now();
    int ans_1 = knapSack(value, weight, dp, maxWeight, n);
    auto e_1 = std :: chrono :: high_resolution_clock :: now();
    std :: chrono :: duration <double> d_1 = e_1 - s_1;

    auto s_2 = std :: chrono :: high_resolution_clock :: now();
    int ans_2 = knap_sack(value, weight, maxWeight);
    auto e_2 = std :: chrono :: high_resolution_clock :: now();
    std :: chrono :: duration <double> d_2 = e_2 - s_2;

    auto s_3 = std :: chrono :: high_resolution_clock :: now();
    int ans_3 = knap_sack_(value, weight, maxWeight);
    auto e_3 = std :: chrono :: high_resolution_clock :: now();
    std :: chrono :: duration <double> d_3 = e_3 - s_3;

    std :: cout << ans << " | " << d.count() << std :: endl
    << ans_1 << " | " << d_1.count() << std :: endl
    << ans_2 << " | " << d_2.count() << std :: endl
    << ans_3 << " | " << d_3.count() << std :: endl;
    return 0;
}