#include<iostream>
#include<vector>
using namespace std;

class Solution{
    public:
    vector<int> friendsFinishedOrder(vector<int> part,vector<int> friends){
        vector<int> sol;
        for(int i=0;i<part.size();i++){
            for(int j=0;j<friends.size();j++){
                if(part[i]==friends[j]){
                    sol.push_back(part[i]);
                }
            }
        }
        return sol;
    }
};

int main(){
    int n,m;
    
    cin>>n;
    cin>>m;
    
    vector<int> part(n);
    vector<int> friends(m);
    
    for(int i=0;i<n;i++){
        cin>>part[i];
    }

    for(int i=0;i<m;i++){
        cin>>friends[i];
    }

    Solution s;
    vector<int> sol = s.friendsFinishedOrder(part,friends);

    for(int i=0;i<sol.size();i++){
        cout<<sol[i]<<" ";
    }
    cout<<endl;
    return 0;
}