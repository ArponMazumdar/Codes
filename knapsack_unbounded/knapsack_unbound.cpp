#include <iostream>
#include <vector>

int CountMaxValue(std :: vector <int>& val, std :: vector <int> &w, int weight, std :: vector <std :: vector <int>> &dp, int &n, int i = 0){
    if(weight == 0 || i >= n){
        return 0;
    }

    if(i == n - 1){
        if(w[i] <= weight){
            return (weight / w[i]) * val[i];
        }
    }

    if(dp[i][weight] != -1){
        return dp[i][weight];
    }

    int take = (w[i] <= weight) ? val[i] + CountMaxValue(val, w, weight - w[i], dp, n, i) : 0;
    int skip = CountMaxValue(val, w, weight, dp, n, i + 1);

    return dp[i][weight] = std :: max(take, skip);
}

int CountMaximumValue(std :: vector <int> &val, std :: vector <int> &w, int &maxWeight){
    int n = val.size();
    std :: vector <std :: vector <int>> dp(n, std :: vector <int> (maxWeight + 1, 0));

    for(int i = w[n - 1]; i <= maxWeight; i++){
        dp[n - 1][i] = (i / w[n - 1]) * val[n - 1];
    }

    for(int i = n - 2; i >= 0; i--){
        for(int j = 1; j <= maxWeight; j++){
            int take = (w[i] <= j) ? val[i] + dp[i][j - w[i]] : 0;
            int skip = dp[i + 1][j];
            dp[i][j] = std :: max(take, skip);
        }
    }

    return dp[0][maxWeight];
}

int maximumValue(std :: vector <int> &val, std :: vector <int> &w, std :: vector <std :: vector <int>> &dp, int &n, int weight, int i = 0){
    if(weight == 0 || i >= n){
        return 0;
    }

    if(i == n - 1){
        if(w[i] <= weight){
            return (weight / w[i]) * val[i]; 
        }

        return 0;
    }

    if(dp[i][weight] != -1){
        return dp[i][weight];
    }

    int maxValue = 0, curr_value = 0;
    for(int j = i; j < n; j++){
        if(w[j] <= weight){
            curr_value = val[j] + maximumValue(val, w, dp, n, weight - w[j], j);
            maxValue = std :: max(maxValue, curr_value);
        }
    }

    return dp[i][weight] = maxValue;
}

int maxValue(std :: vector <int> &val, std :: vector <int> &w, int maxWeight){
    int n = w.size();
    std :: vector <std :: vector <int>> dp(n, std :: vector <int> (maxWeight + 1, 0));

    for(int i = 0; i <= maxWeight; i++){
        if(w[n - 1] <= i){
            dp[n - 1][i] = (i / w[n - 1]) * val[n - 1];
        }
    }

    for(int index = n - 2; index >= 0; index--){
        for(int j = 0; j <= maxWeight; j++){
            int maxVal = 0;
            int curr_max = 0;
            for(int i = index; i < n; i++){
                if(w[i] <= j){
                    curr_max = val[i] + dp[i][j - w[i]];
                    maxVal = std :: max(maxVal, curr_max);
                }
            }
            dp[index][j] = maxVal;
        }
    }
    return dp[0][maxWeight];
}

int main(){
    std :: vector <int> value = {5, 11, 13, 7, 15, 10, 22, 33, 14, 21};
    std :: vector <int> weight = {2, 4, 6, 4, 3, 5, 2, 7, 1, 4};
    int maxWeight = 501;
    int n = value.size();
    std :: vector <std :: vector <int>> dp(n, std :: vector <int> (maxWeight + 1, -1));
    int ans = maximumValue(value, weight, dp, n, maxWeight);
    int ans_1 = maxValue(value, weight, maxWeight);
    dp.assign(n, std :: vector <int> (maxWeight + 1, -1));
    int ans_2 = CountMaxValue(value, weight, maxWeight, dp, n);
    int ans_3 = CountMaximumValue(value, weight, maxWeight);
    std :: cout << ans << std :: endl << ans_1 << std :: endl << ans_2 << std :: endl << ans_3 << std :: endl;
    return 0;
}