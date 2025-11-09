#include <iostream>
#include <vector>

bool canCross(std :: vector < int > &stones, std :: vector <std :: vector < int >> &dp, int k = 1, int i = 0){
    if(i == stones.size() - 1){
        return true;
    }

    if(i == stones.size()){
        return false;
    }

    if(dp[i][k] != -1){
        return dp[i][k];
    }

    if(i == 0){
        if(stones[i + 1] - stones[i] == 1){
            return dp[i][k] = canCross(stones, dp, k, i + 1);
        }
        else return dp[i][k] = false;
    }

    bool CanCross = false;
    bool curr_jump = false;
    int  n = k + 1;

    for(int j = i + 1; j < stones.size(); j++){
        n = k + 1;
        int requiredJump = stones[j] - stones[i];
        while(n >= k - 1){
            if(requiredJump == n){
                curr_jump = canCross(stones, dp, n, j);
            }
            if(requiredJump > n){
                break;
            }
            n--;
        }
        CanCross = CanCross || curr_jump;
    }
    return dp[i][k] = (CanCross || curr_jump);
}

int main(){
    std :: vector < int > stones = {0, 1, 3, 5, 6, 8, 12, 17};
    int n = stones.size();
    std :: vector <std :: vector < int >> dp(n, std :: vector < int >(n, -1));
    if(canCross(stones, dp)){
        std :: cout <<"can cross the river" << std :: endl;
    }
    else{
        std :: cout <<"can't cross the river" << std :: endl;
    }
    return 0;
}