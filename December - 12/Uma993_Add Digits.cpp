#include<iostream>
using namespace std;

class Solution {
public:
    int addDigits(int num) {
        int sum=0,digit=0;
        while(num>0 || sum>9)
        {
            if(num==0 & sum>9){
            num=sum;
            sum=0;
            }
            digit = num%10;
            sum+=digit;
            num=num/10;
        }
        if(num==0)
        return sum; 
        return sum;
    }
};

int main(){
    int n;
    cin>>n;
    Solution s;
    int ans = s.addDigits(n);
    cout<<ans<<endl;
    return 0;
}