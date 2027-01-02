#include<iostream>
#include<vector>
using namespace std;

int snackPairCounter(vector<int> &nums, int tar)
{
    if(nums.size()<2)
        return 0;
    int noOfPairs = 0;
    for(int left = 0 ; left<nums.size()-2 ; left++)
    {
        for(int right = left+2 ; right<nums.size() ; right++)
        {
            if(nums[left]+nums[right]==tar)
                noOfPairs++;
        }
    }
    return noOfPairs;
    
}

int main(){
    int n,temp,target,ans;
    vector<int>arr;
    cin>>n;
    for(int i = 0 ; i<n ; i++){
        cin>>temp;
        arr.push_back(temp);
    }
    cin>>target;
    ans = snackPairCounter(arr,target);
    cout<<ans;
    return 0;

}