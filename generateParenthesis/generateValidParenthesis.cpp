#include <iostream>
#include <vector>
#include <string>

std :: vector <std :: string> GenerateParentheses(int &n, int openCount = 0, int closeCount = 0){
    if(openCount == n && closeCount == n){
        return {""};
    }

    std :: vector <std :: string> ans;
    if(openCount < n){
        for(std :: string row : GenerateParentheses(n, openCount + 1, closeCount)){
            ans.push_back("(" + row);
        }
    }

    if(openCount > 0 && closeCount < openCount){
        for(std :: string row : GenerateParentheses(n, openCount, closeCount + 1)){
            ans.push_back(")" + row);
        }
    }

    return ans;
}

int main(){
    int n = 12;
    std :: vector <std :: string> ans = GenerateParentheses(n);

    int count = 0;
    for(std :: string row : ans){
        std :: cout << row << std :: endl;
        count++;
    }

    std :: cout <<"total parentheses generated : " << count << std :: endl;
    return 0;
}