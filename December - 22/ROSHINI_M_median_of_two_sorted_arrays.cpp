#include <bits/stdc++.h>
using namespace std;

double findMedian(const vector<int>& nums1, const vector<int>& nums2)
{
    int l1 = nums1.size();
    int l2 = nums2.size();

    if (l1 > l2)
        return findMedian(nums2, nums1);

    int half = (l1 + l2) / 2;
    int low = 0, high = l1;

    while (low <= high)
    {
        int i = (low + high) / 2;
        int j = half - i;

        int left1 = (i > 0) ? nums1[i - 1] : INT_MIN;
        int right1 = (i < l1) ? nums1[i] : INT_MAX;

        int left2 = (j > 0) ? nums2[j - 1] : INT_MIN;
        int right2 = (j < l2) ? nums2[j] : INT_MAX;

        if (left1 <= right2 && left2 <= right1)
        {
            if ((l1 + l2) % 2 == 0)
                return (max(left1, left2) + (double)min(right1, right2)) / 2.0;

            return min(right1, right2);
        }
        else if (left1 > right2)
            high = i - 1;
        else
            low = i + 1;
    }

    return 0.0;
}

int main()
{
    int l1, l2;
    cin >> l1 >> l2;

    vector<int> nums1(l1), nums2(l2);

    for (int i = 0; i < l1; i++)
        cin >> nums1[i];

    for (int i = 0; i < l2; i++)
        cin >> nums2[i];

    cout << fixed << setprecision(5) << findMedian(nums1, nums2);
    return 0;
}