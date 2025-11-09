#include <iostream>
#include <vector>
#include <algorithm>

int minimumCost(std :: vector <int> &cost , std :: vector <int> &minCost , int nStair , int iStair){
    if(iStair == nStair - 1){
        return cost[nStair - 1];
    }
    
    if(iStair == nStair){
        return 0;
    }

    if(minCost[iStair] != -1){
        return minCost[iStair];
    }

    minCost[iStair] = cost[iStair] + std :: min(minimumCost(cost , minCost , nStair , iStair + 1) , minimumCost(cost , minCost , nStair , iStair + 2));
    return minCost[iStair];
}

int minCost(std :: vector <int> &cost){
    int n = cost.size();
    std :: vector <int> dp(n + 1, 0);
    dp[n - 1] = cost[n - 1];

    for(int i = n - 2; i >= 0; i--){
        dp[i] = cost[i] + std :: min(dp[i + 1], dp[i + 2]);
    }
    return std :: min(dp[0], dp[1]);
}

int minimum_Cost(std :: vector <int> &cost){
    int n = cost.size();
    int curr_last = cost[n - 1];
    int curr_second_last = cost[n - 2];
    int curr = 0;

    for(int i = n - 3; i >= 0; i--){
        curr = cost[i] + std :: min(curr_last, curr_second_last);
        curr_last = curr_second_last;
        curr_second_last = curr;
    }
    return std :: min(curr_second_last, curr_last);
}

int main(){
    std :: vector <int> cost = {1 , 0 , 2 , 2, 6, 1, 1, 100, 2, 1, 90, 1, 110, 20, 0, 10, 6, 1, 1, 2, 100, 200};
    int nStair = cost.size();
    std :: vector <int> dp(nStair - 1 , -1);
    int ans = std :: min(minimumCost(cost , dp , nStair , 0) , minimumCost(cost , dp , nStair , 1));
    int ans_1 = minCost(cost);
    int ans_2 = minimum_Cost(cost);
    std :: cout << ans << std :: endl << ans_1 << std :: endl << ans_2; 
    return 0;
}