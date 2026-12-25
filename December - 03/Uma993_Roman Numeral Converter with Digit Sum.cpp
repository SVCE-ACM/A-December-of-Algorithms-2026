#include<iostream>
#include<vector>
#include<unordered_map>
using namespace std;

class Solution{
    public:
    int romanToInteger(string s){
        int num = 0;
        unordered_map<char,int> mp = {{'I',1},{'V',5},{'X',10},{'L',50},{'C',100},{'D',500},{'M',1000}};
        int i=0,n=s.size();
        while(i<n){
            if(i<n-1 && mp[s[i]]<mp[s[i+1]]){
                num += mp[s[i+1]]-mp[s[i]];
                i += 2;
            }
            else{
                num += mp[s[i]];
                i++;
            }
        }

        return num;
    }

    int sumOfDigits(int num){
        int sum = 0;
        while(num>0){
            int temp = num;
            int digit = temp%10;
            sum+=digit;
            num=num/10;
        }
        return sum;
    }
};

int main(){
    string s;
    cin>>s;
    Solution sol;
    int num = sol.romanToInteger(s);
    int sum = sol.sumOfDigits(num);
    cout<<num<<" "<<sum<<endl;
    return 0;
}