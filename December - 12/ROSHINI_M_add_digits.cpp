#include<iostream>
using namespace std;

int countSum(int num)
{
	int rem,sum = 0;
	while(num)
	{
		rem=num%10;
		sum+=rem;
		num/=10;
	}
	return sum;
}

int addDigits(int num)
{
	while(num/10!=0)
		num=countSum(num);
	return num;
}

int main(){
	int num,ans;
	cin>>num;
	ans = addDigits(num);
	cout<<ans;
}