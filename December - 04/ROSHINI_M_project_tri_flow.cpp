#include<iostream>
#include<vector>
using namespace std;

bool isTrionicArray(vector<int> & a)
{
	bool trionic = false, acc=false, reAcc = false,dec = false, noRepeat = true;
	for(int i = 0 ; i<a.size()-1 ; i++)
	{
		if(a[i]==a[i+1])
			{
				noRepeat = false;
				break;
			}
		if(a[i]>a[i+1])
		{
			if(acc && !reAcc)
				dec = true;
			else
				{
					dec = false;
					break;
				}
		}
		else
		{
			if(!acc)
				acc = true;
			else if(!reAcc && dec)
				reAcc = true;
		}
	}
	if(acc&& dec && reAcc && noRepeat)
		trionic = true;
	return trionic;
}

int main(){
	int n,temp;
	vector<int> a;
	cin>>n;
	for(int i = 0 ; i<n ; i++)
	{
		cin>>temp;
		a.push_back(temp);
	}
	isTrionicArray(a) ? cout<<"true" : cout<<"false";
	return 0;
}