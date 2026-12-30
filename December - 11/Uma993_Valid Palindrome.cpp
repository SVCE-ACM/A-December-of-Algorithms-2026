#include<iostream>
#include<cctype>
#include<string>
#include<algorithm>
using namespace std;

class Solution{
    public:
    bool checkPalindrome(string s){
        bool flag = true;
        for(auto &c:s){
            c = tolower(c);
        }

        s.erase(remove(s.begin(),s.end(),' '),s.end());

        s.erase(remove_if(s.begin(),s.end(), [](char c){
            return !isalnum(c);
        }),s.end());
        
        int i=0,j=s.size()-1;

        while(i<j){
            if(s[i]!=s[j]){
                flag = false;
            }
            i++;
            j--;
        }
        return flag;
    }   
};

int main(){
    string str;
    cin>>str;
    Solution s;
    bool val = s.checkPalindrome(str);
    cout<<boolalpha<<val<<endl;
    return 0;
}