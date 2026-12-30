#include<iostream>
#include<vector>
using namespace std;

class Solution{
    public:
    int smallestSubarray(vector<int> nums,int x){
        int ans = INT_MAX;
        int sum = 0;

        for(int l=0,r=0;r<nums.size();++r){
            sum += nums[r];
            while(sum>x){
                ans = min(ans,r-l+1);
                sum -= nums[l++];
            }
        }
        return ans == INT_MAX?0:ans;
    }
};

int main(){
    int n,x;
    cin>>n;
    cin>>x;
    vector<int> arr(n);
    for(int i=0;i<arr.size();i++){
        cin>>arr[i];
    }
    Solution s;
    int ans = s.smallestSubarray(arr,x);
    cout<<ans<<endl;
    return 0;
}