#include <iostream>
#include <vector>

//memoization function to compute fib...
int fibonacci(int n, std :: vector <int> &dp){
    if(n == 0 || n == 1){
        return n;
    }

    if(dp[n] != -1){
        return dp[n];
    }

    dp[n] = fibonacci(n - 1, dp) + fibonacci(n - 2, dp);
    return dp[n];
}

//tabulation function to compute fib...
int fibonacciTab(int n, std :: vector <int> &dp){
    dp[0] = 0;
    dp[1] = 1;

    for(int i = 2; i <= n; i++){
        dp[i] = dp[i - 1] + dp[i - 2];
    }

    return dp[n];
}

int main(){
    int n = 10;
    std :: vector <int> dp(n + 1, -1);
    std :: cout << "Fibonacci of " << n << " using memoization: " << fibonacci(n, dp) << std :: endl;
    std :: fill(dp.begin(), dp.end(), -1);
    std :: cout << "Fibonacci of " << n << " using tabulation: " << fibonacciTab(n, dp) << std :: endl;
    return 0;
}