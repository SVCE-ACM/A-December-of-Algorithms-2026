#include<iostream>
#include<vector>
#include<unordered_map>
#include<map>
using namespace std;

class Solution{
    public:
    map<int,int> twoSumMinDis(vector<int> nums, int d, int t){
        unordered_map<int,int> mp;
        map<int,int>  sol;
        for(int i=0;i<nums.size();i++){
            int v = t-nums[i];

            int idx = i-d;

            if(d==0){
                idx = i-1;
            }

            if(idx>=0){
                mp.insert({nums[idx],idx});
            }

            if(mp.find(v)!= mp.end()){
                sol.insert({i,mp[v]});
            }
            
        }
        return sol;
    }
};

int main(){
    int n,t,d;
    cin>>n;
    cin>>t;
    cin>>d;
    vector<int> nums(n);
    for(int i=0;i<nums.size();i++){
        cin>>nums[i];
    }
    Solution s;
    map<int,int> sol = s.twoSumMinDis(nums,d,t);
    
    if(sol.empty()){
        cout<<"-1 -1"<<endl;
    }
    else{
        auto it = sol.begin();
        cout<<it->second<<" "<<it->first<<endl;
    }

    return 0;
}