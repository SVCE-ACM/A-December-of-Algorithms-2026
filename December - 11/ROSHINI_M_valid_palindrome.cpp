#include<iostream>
#include<string>
#include<cctype>
using namespace std;

bool validPalindrome(string &s)
{
	bool palindrome = true;
	int left = 0, right = s.length()-1;
	while(left<right)
	{
		while(left<right && !isalnum(s[left]))
			left++;
		while(left<right && !isalnum(s[right]))
			right--;
		if(tolower(s[left])!=tolower(s[right]))
		{
			palindrome = false;
			break;
		}
		left++;
		right--;
	}
	return palindrome;
}

int main(){
	string s;
	getline(cin,s);
	if(validPalindrome(s))
		cout<<"true";
	else
		cout<<"false";
}