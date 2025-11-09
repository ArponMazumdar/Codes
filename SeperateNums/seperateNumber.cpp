#include <iostream>
#include <vector>
#include <string>

bool isValidNumber(std :: string &s, int i, int &currLen, int j, int &prvLen){
    if(currLen > prvLen){
        return true;
    }
    if(currLen == prvLen){
        for(int x = 0; x < currLen; x++){
            if(s[i + x] > s[j + x]){
                return true;
            }
            else if(s[i + x] < s[j + x]){
                return false;
            }
        }
    }
    return true;
}

int countWays(std :: string &s, std :: vector <std :: vector <int>> &dp, int &n, int i = 0, int len = 1){
    //base case
    if(i == n) return 1;

    if(s[i] == '0'){
        return dp[i][len] = 0;
    }

    //if(i > n) return 0;

    int count = 0;
    for(int j = len; j + i <= n; j++){
        if(dp[i][j] != -1 && isValidNumber(s, i, j, i - len, len)){
            count += dp[i][j];
            continue;
        }
        if(i == 0 || isValidNumber(s, i, j, i - len, len)){
            dp[i][j] = countWays(s, dp, n, i + j, j);
            count += dp[i][j];
        } 
    }
    return count;
}

int main(){
    std :: string s = "242130966";
    int n = s.size();
    std :: vector <std :: vector <int>> dp(n, std :: vector <int>(n + 1, -1));
    std :: cout <<"number of ways to seperate number = " << countWays(s, dp, n);
    return 0;
}