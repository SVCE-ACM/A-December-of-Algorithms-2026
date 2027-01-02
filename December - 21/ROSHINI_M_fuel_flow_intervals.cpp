#include<bits/stdc++.h>
using namespace std;

long long countSubarray(const vector<int>&arr, int k)
{
    unordered_map<long long, long long> mp;
    mp[0] = 1;

    long long curr = 0,ans = 0;
    for(int i = 0 ; i<arr.size() ; i++){
        curr+=arr[i];
        long long target = curr-k;

        auto it = mp.find(target);
        if(it!=mp.end())
            ans+=it->second;

        mp[curr]++;
    }
    return ans;
}

int main(){
    int n,k,temp;
    cin>>n>>k;
    vector<int> arr(n);
    for(int i = 0 ; i<n ; i++){
        cin>>temp;
        arr[i] = temp;
    }
    cout<<countSubarray(arr,k);
}