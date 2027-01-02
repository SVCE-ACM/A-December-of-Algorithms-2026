#include<iostream>
#include<vector>
using namespace std;

int findKthElement(vector<int>& a, vector<int>& b,int k)
{
	int n = a.size();
	int m = b.size();
	int i = 0 , j = 0,count = 0, temp;
	while(i<n && j < m && count < k)
	{
		if(a[i]<b[j])
			{
				temp = a[i++];
				count++;
			}
		else
			{
				temp = b[j++];
				count++;
			}
	}
	while(i<n && count < k)
		{
			temp = a[i++];
			count++;
		}
	while(j<m && count < k)
		{
			temp = b[j++];
			count++;
		}
	return temp;
}

int main(){
	int n,m,k,temp,ans;
	cin>>n>>m>>k;
	vector<int> a,b;
	a.reserve(n);
	b.reserve(m);
	for(int i = 0 ; i < n ; i++)
	{
		cin>>temp;
		a.push_back(temp);
	}
	for(int i = 0 ; i < m ; i++)
	{
		cin>>temp;
		b.push_back(temp);
	}
	ans = findKthElement(a,b,k);
	cout<<ans<<endl;
	return 0;
	
}