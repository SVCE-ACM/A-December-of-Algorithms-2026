#include<iostream>
#include<vector>
using namespace std;

class Solution{
    public:
    int kthElement(vector<int> a,vector<int> b, int k){
        vector<int> merged;
        int i=0,j=0;
        while(i<a.size()||j<b.size()){
            if(i==a.size()){
                merged.push_back(b[j]);
                j++;
                continue;
            }
            
            else if(j==b.size()){
                merged.push_back(a[i]);
                i++;
                continue;
            }

            if(a[i]<=b[j]){
                merged.push_back(a[i]);
                i++;
            }
            else{
                merged.push_back(b[j]);
                j++;
            }
        }
        return merged[k-1];
    }
};

int main(){
    int n,m,k;
    cin>>n;
    cin>>m;
    cin>>k;
    vector<int> a;
    vector<int> b;

    while(n>0){
        int x;
        cin>>x;
        a.push_back(x);
        n--;
    }

    while(m>0){
        int y;
        cin>>y;
        b.push_back(y);
        m--;
    }
    Solution s;
    int ans = s.kthElement(a,b,k);

    cout<<ans<<endl;

    return 0;
}