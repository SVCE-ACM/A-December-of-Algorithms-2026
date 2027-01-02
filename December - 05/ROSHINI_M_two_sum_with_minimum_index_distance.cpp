#include<iostream>
#include<vector>
#include<unordered_map>
using namespace std;

vector<int> twoSum(vector<int> &nums, int t, int d)
{
	vector<int> ans(2,-1);
	unordered_map<int,int> mp;
	for(int j = d ; j<nums.size() ;j++)
	{
		int i = j-d;//eligible index
		
		if(mp.find(nums[i])==mp.end())//inserting element as key with it's index as value in map without repeatition
			mp[nums[i]] = i;
		
		auto it = mp.find(t-nums[j]);
		if(it!=mp.end())
			{
				ans[0] = it->second;
				ans[1] = j;
				break;
			}		
	}
	return ans;
}

int main(){
	int n,t,d,temp;
	vector<int> a,ans;
	cin>>n>>t>>d;
	for(int i = 0 ; i < n ; i++ )
	{
		cin>>temp;
		a.push_back(temp);
	}
	ans = twoSum(a,t,d);
	cout<<ans[0]<<" "<<ans[1];
}