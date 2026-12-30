#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

class Solution{
    public:
    vector<int> sumOfReg(vector<int> reg){
        vector<int> sol;
        int sum = 0;
        for(int i=0;i<reg.size();i++){
            sum+=reg[i];
            sol.push_back(sum);
        }
        return sol;
    }

};

int main(){
    int n;
    cin>>n;
    vector<int> reg(n);
    for(int i=0;i<reg.size();i++){
        cin>>reg[i];
    }
    Solution s;
    vector<int> sol = s.sumOfReg(reg);
    for(int i=0;i<sol.size();i++){
        cout<<sol[i]<<" ";
    }
    cout<<endl;
    return 0;
}