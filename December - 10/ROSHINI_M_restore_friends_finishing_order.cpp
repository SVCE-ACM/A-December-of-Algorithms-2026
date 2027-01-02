#include<iostream>
#include<vector>
#include<unordered_set>
using namespace std;

vector<int> restoreOrder(const vector<int>&order,const unordered_set<int>&friends)
{


	vector<int> ans;
	for(int i = 0 ; i < order.size() ; i++)
	{
		if(friends.find(order[i])!=friends.end())
			ans.push_back(order[i]);
		
	}
	return ans;
}

void display(const vector<int> &nums)
{
	for(int x : nums)
		cout<<x<<" ";
}

int main(){
	int n,m,temp;
	vector<int> order,ans;
	unordered_set<int>friends;
	cin>>n>>m;
	for(int i = 0 ; i<n ; i++)
	{
		cin>>temp;
		order.push_back(temp);
	}
	for(int i = 0  ; i<m ; i++)
	{
		cin>>temp;
		friends.insert(temp);
	}
	ans = restoreOrder(order,friends);
	display(ans);
	return 0;
}