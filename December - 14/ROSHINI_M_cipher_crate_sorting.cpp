#include<bits/stdc++.h>
using namespace std;

vector<int> groupAnagram(const vector<string> &nums)
{
	unordered_map<string,int> mp;
	vector<int> result(2,0);
	for(const string &x : nums)
		{
			string key = x;
			sort(key.begin(),key.end());
			mp[key]++;
			if(result[1]<mp[key])
					result[1] = mp[key];
		}
	result[0]=mp.size();
	return result;
}

int main(){
	int n;
	string temp;
	vector<string> crates;
	vector<int> result;
	cin>>n;
	for(int i = 0 ; i<n ; i++)
	{
		cin>>temp;
		crates.push_back(temp);
	}
	result = groupAnagram(crates);
	cout<<result[0]<<' '<<result[1];
}