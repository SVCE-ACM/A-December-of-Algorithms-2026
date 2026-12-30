#include<iostream>
#include<vector>
using namespace std;

class Solution{
    public:
    int snackPairs(vector<int> snacks,int target){
        int count = 0;
        for(int i=0;i<snacks.size();i++){
            for(int j=i+2;j<snacks.size();j++){
                if(snacks[i]+snacks[j]==target){
                    count++;
                }
            }
        }
        return count;
    }

};

int main(){
    int n;
    cin>>n;
    vector<int> snack;
    while(n>0){
        int s;
        cin>>s;
        snack.push_back(s);   
        n--;
    }
    int t;
    cin>>t;
    Solution s;
    int sol = s.snackPairs(snack,t);
    cout<<sol<<endl;

    return 0;
}
