#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

class Solution{
    public:
    vector<string> sortByLength(vector<string> list){
        stable_sort(list.begin(),list.end(),[](string a, string b){
            return a.size()<b.size();
        });
        return list;
    }

};

int main(){
    int n;
    cin>>n;
    vector<string> list(n);
    for(int i=0;i<n;i++){
        cin>>list[i];
    }
    Solution s;
    vector<string> newList = s.sortByLength(list);
    for(int i=0;i<newList.size();i++){
        cout<<newList[i]<<" ";
    }
    cout<<endl;
    return 0;
}