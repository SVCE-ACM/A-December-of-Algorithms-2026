#include <iostream>
#include <vector>
using namespace std;

vector<long long> resourceTracker(const vector<long long>& nums)
{
    vector<long long> ans(nums);

    for (int i = 1; i < ans.size(); i++)
        ans[i] += ans[i - 1];

    return ans;
}

void display(const vector<long long>& nums)
{
    for (long long x : nums)
        cout << x << ' ';
    cout << endl;
}

int main()
{
    int n;
    cin >> n;

    vector<long long> arr(n);
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    vector<long long> ans = resourceTracker(arr);
    display(ans);

    return 0;
}