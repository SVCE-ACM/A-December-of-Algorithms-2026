#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

long long countBalance(vector<int> &arr)
{
	int left = 1,right = arr.size()-1;
	long long count=0;
	sort(arr.begin(),arr.end());
	for(int i = 0 ; i<arr.size()-2 ; i++)
	{
		if(i>0 && arr[i]==arr[i-1])
			continue;
		
		left = i+1;
		right = arr.size()-1;
		while(left<right)
		{
			int curr = arr[left] +arr[right] + arr[i];
			if(curr<0)
				left++;
			else if(curr>0)
				right--;
			else
			{
				count++;
				left++;
				right--;
				while(left<right && arr[left-1]==arr[left])
					left++;
				while(left<right && arr[right+1]==arr[right])
					right--;
			}
		}
	}
	return count;
}

int main(){
	int n,temp;
	long long ans;
	vector<int> arr;
	cin>>n;
	for(int i = 0 ; i<n ; i++)
	{
		cin>>temp;
		arr.push_back(temp);
	}
	ans = countBalance(arr);
	cout<<ans;
}