#include<bits/stdc++.h>
using namespace std;

vector<int> romanNumericalConverter(string s)
{
	unordered_map<char,int> value = {
		{'I',1},
		{'V',5},
		{'X',10},
		{'L',50},
		{'C',100},
		{'D',500},
		{'M',1000},
	};
	vector<int> ans(2);
	int i;
	for( i = 0 ; i<s.length()-1 ; i++ )
	{
		if(value[s[i]]<value[s[i+1]])
			ans[0]-=value[s[i]];
		else
			ans[0]+=value[s[i]];
	}
	ans[0]+=value[s[i]];
	
	// finding the sum
	int n = ans[0],rem;
	while(n!=0)
	{
		rem = n%10;
		ans[1]+=rem;
		n/=10;
	}

	return ans;
}

int main()
{
	string s;
	vector<int> ans(2);
	cin>>s;
	ans = romanNumericalConverter(s);
	cout<<ans[0]<<" "<<ans[1];
	
}