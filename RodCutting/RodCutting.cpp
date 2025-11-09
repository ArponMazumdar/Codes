#include <iostream>
#include <vector>
#include <chrono>

int maxRodPrice(std :: vector <int> &price, std :: vector <std :: vector <int>> &dp, int n, int i = 0){
    if(n == 0){
        return 0;
    }

    if(i == n - 1){
        return price[i];
    }

    if(dp[i][n] != -1){
        return dp[i][n];
    }

    int maxPrice = 0, currPrice = 0;
    for(int j = i; j < n; j++){
        currPrice = price[j] + maxRodPrice(price, dp, n - j - 1, j);
        maxPrice = std :: max(maxPrice, currPrice);
    }

    return dp[i][n] = maxPrice;
}

int max_price(std :: vector <int> &price, std :: vector <std :: vector <int>> &dp, int &n, int l, int i = 0){
    if(l == 0){
        return 0;
    }

    if(i == n - 1){
        return (l <= n) ? price[i] * (n / l) : 0;
    }

    if(dp[i][l] != -1){
        return dp[i][l];
    }

    int currPrice = 0;
    int maxPrice = -1e9;
    for(int j = i; j < n; j++){
        int len = j + 1;
        if(len <= l){
            currPrice = price[j] + max_price(price, dp, n, l - len, j);
            maxPrice = std :: max(currPrice, maxPrice);
        }
       
    }
    return dp[i][l] = maxPrice;
}

int main(){
    std :: vector <int> price = {6, 8, 9, 9, 10, 11, 13, 17, 21, 27, 36, 37, 39, 40, 44, 51, 57, 61, 70, 79, 81, 88, 90};
    int n = price.size();
    std :: vector <std :: vector <int>> dp (n, std :: vector <int> (n + 1, -1));

    auto s = std :: chrono :: high_resolution_clock :: now();
    int ans = maxRodPrice(price, dp, n);
    auto e = std :: chrono :: high_resolution_clock :: now();
    std :: chrono :: duration <double> d = e - s;

    dp.assign(n, std :: vector <int>(n + 1, -1));

    auto s_1 = std :: chrono :: high_resolution_clock :: now();
    int ans_1 = max_price(price, dp, n, n);
    auto e_1 = std :: chrono :: high_resolution_clock :: now();
    std :: chrono :: duration <double> d_1 = e_1 - s_1;

    std :: cout << ans << " | " << d.count() << std :: endl
    << ans_1 << " | " << d_1.count() << std :: endl;
    return 0;
}