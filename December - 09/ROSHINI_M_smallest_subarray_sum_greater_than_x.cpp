#include<iostream>
#include<vector>
using namespace std;

int smallestSubarray(vector<int>&arr, int target)
{
	int left = 0, right = 0, ans = 0,sum=0;
	for( ; right<arr.size() ; right++)
	{
		sum+=arr[right];
		while(sum>target)
		{
			int len = right-left + 1; 
			if(!ans || ans>len )
				ans = len;
			sum-=arr[left];
			left++;
		}
		
	}
	return ans;
}

int main(){
	int n, temp,target,ans;
	vector<int> arr;
	cin>>n>>target;
	for(int i = 0 ; i<n ; i++)
	{
		cin>>temp;
		arr.push_back(temp);
	}
	ans = smallestSubarray(arr,target);
	cout<<ans;
	return 0;
}