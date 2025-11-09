#include <iostream>
#include <vector>

int climbNstair(int &n, std :: vector <int> &dp, int i = 0){
    if(i > n){
        return 0;
    }
    if(i == n){
        return 1;
    }
    if(dp[i] != -1){
        return dp[i];
    }

    return dp[i] = climbNstair(n, dp, i + 1) + climbNstair(n, dp, i + 2);
}

int CountNumber(int &n, int i = -1){
    if(i == n - 1) return 1;

    if(i == n) return 0;

    return CountNumber(n, i + 1) + CountNumber(n, i + 2);
}

int main(){
    int nStair = 9;
    std :: vector <int> dp(nStair + 1, -1);
    int n = climbNstair(nStair, dp);
    std :: cout <<"distinct ways = " << n << std :: endl; 
    return 0;
}