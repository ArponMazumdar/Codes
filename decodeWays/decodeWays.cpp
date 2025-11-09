#include <iostream>
#include <vector>
#include <string>

int CountWays(std :: string &message, std :: vector <int> &dp, int &n, int i = 0){
    if(i == n){
        return 1;
    }
    if(message[i] == '0'){
        return dp[i] = 0;
    }
    if(i > n){
        return 0;
    }
    if(dp[i] != -1){
        return dp[i];
    }

    dp[i] = (message[i] == '0') ? 0 : CountWays(message, dp, n, i + 1);

    if(i <= n - 2 && message[i] == '1'){
        dp[i] += CountWays(message, dp, n, i + 2);
    }

    if(i <= n - 2 && message[i] == '2' && message[i + 1] <= '6'){
        dp[i] += CountWays(message, dp, n, i + 2);
    }

    return dp[i];
}

int CountWaysTabulation(std :: string message){
    int n = message.size();
    std :: vector <int> dp(n + 1, 0);

    dp[n] = 1;

    for(int i = n - 1; i >= 0; i--){
        if(message[i] != '0'){
            dp[i] += dp[i + 1];
        }

        if(i <= n - 2 && (message[i] == '1' || (message[i] == '2' && message[i + 1] <= '6'))){
            dp[i] += dp[i + 2];
        }
    }

    return dp[0];
}

int main(){
    std :: string message = "20102";
    std :: cout << "number of ways to decode = " << CountWaysTabulation(message) << std :: endl;
    int n = message.size();
    std :: vector <int> dp(n, -1);
    std :: cout <<"number of ways to decode = " << CountWays(message, dp, n) << std :: endl;
    return 0;
}