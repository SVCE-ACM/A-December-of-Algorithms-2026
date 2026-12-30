#include<iostream>
#include<vector>
using namespace std;

class Solution{
    public:
    bool validTrionicArray(vector<int> nums){
        bool acc=false,dec=false,rec=false;
        if(nums[0] >= nums[1]){
            return false;
        }
        for(int i=0;i<nums.size()-1;i++){
            if(nums[i] == nums[i+1]){
                return false;
            }
            if(nums[i]<nums[i+1] && !acc){
                acc = true;
            }
            else if(nums[i]>nums[i+1] && acc && !dec){
                dec = true;
            }
            else if(nums[i]<nums[i+1] && acc && dec){
                rec = true;
            }
            else if(nums[i]>nums[i+1] && rec){
                return false;
            }
        }

        if(acc && dec && rec){
            return true;
        }

        return false;
    }
};

int main(){
    int n;
    cin>>n;
    vector<int> nums(n);
    for(int i=0;i<nums.size();i++){
        cin>>nums[i];
    }
    Solution s;
    bool val = s.validTrionicArray(nums);
    cout<<boolalpha<<val<<endl;
    return 0;
}
