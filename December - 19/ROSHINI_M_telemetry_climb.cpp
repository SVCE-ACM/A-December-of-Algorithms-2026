#include<bits/stdc++.h>
using namespace std;

vector<long long> telementryClimb(const vector<int> &arr){
int MOD = 1'000'000'007;
    vector<int> len(arr.size(),1);
    vector<long long> count(arr.size(),1), res(2);
    for(int i = arr.size()-2 ; i>=0 ; i--){
        for(int j = i+1 ; j<arr.size() ; j++){
            if(arr[j]>arr[i]){
                if(len[i] < len[j]+1 )
                {
                    len[i] = len[j]+1;
                    count[i] = count[j];
                }

                else if(len[i] == len[j]+1){
                    count[i] = (count[i] + count[j])%MOD;
                }
            }
            
            
        }
    }

    int max = *max_element(len.begin(),len.end());
    long long  totalCount=0;
    for(int i = 0 ; i<len.size() ; i++)
    {
        if(len[i]==max )
            totalCount = (totalCount+count[i])%MOD;   
    }

    res[0] = max;
    res[1] = totalCount;

    return res;
}

int main(){
    int n,temp;
    cin>>n;
    vector<int> arr(n);
    vector<long long> res(2);
    for(int i = 0 ; i<n ; i++){
        cin>>temp;
        arr[i] = temp;
    }
    res = telementryClimb(arr);
    cout<<res[0]<<' '<<res[1];
}