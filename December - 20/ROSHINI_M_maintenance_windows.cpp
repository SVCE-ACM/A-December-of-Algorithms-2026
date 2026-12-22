#include<bits/stdc++.h>
using namespace std;

vector<long long> mergeWindows(vector<pair<int,int>>&ranges)
{
    sort(ranges.begin(),ranges.end());
    vector<pair<int,int>> merged;

    for(const pair<int,int> &pair : ranges)
    {
        if(merged.empty() || pair.first>merged.back().second)
            merged.push_back(pair);
        else
            merged.back().second = max(merged.back().second , pair.second);
    }
    long long sum = 0;
    for(const pair<int,int> &pair : merged)
        sum+=(pair.second-pair.first+1);
    
    return {merged.size(), sum};
}

int main(){
    int n,a,b;
    cin>>n;
    vector<pair<int,int>> ranges;
    ranges.reserve(n);
    vector<long long> res(2);
    for(int i = 0 ; i<n ;i++)
    {
        cin>>a>>b;
        ranges.push_back({a,b});
    }
    res = mergeWindows(ranges);
    cout<<res[0]<<' '<<res[1];
}