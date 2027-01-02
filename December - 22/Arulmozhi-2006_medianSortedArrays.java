import java.util.*;

class Solution {
    public double medianSortedArrays(int[] nums1, int[] nums2) {
        int m = nums1.length, n = nums2.length;
        if (m > n) {
            return medianSortedArrays(nums2, nums1);
        }
        int totalLeft = (m + n + 1) / 2;
        int low = 0, high = m;
        while (low <= high) {
            int mid1 = low + (high - low) / 2;
            int mid2 = totalLeft - mid1;

            int left1 = (mid1 == 0) ? Integer.MIN_VALUE : nums1[mid1 - 1];
            int right1 = (mid1 == m) ? Integer.MAX_VALUE : nums1[mid1];

            int left2 = (mid2 == 0) ? Integer.MIN_VALUE : nums2[mid2 - 1];
            int right2 = (mid2 == n) ? Integer.MAX_VALUE : nums2[mid2];

            if (left1 <= right2 && left2 <= right1) {
                if ((m + n) % 2 == 1) {
                    return Math.max(left1, left2);
                }
                return ((double) Math.max(left1, left2)
                        + Math.min(right1, right2)) / 2.0;
            }
            else if (left1 > right2) {
                high = mid1 - 1;
            }
            else {
                low = mid1 + 1;
            }
        }

        return 0.0;
    }
}

class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int m = sc.nextInt();
        int n = sc.nextInt();

        int[] nums1 = new int[m];
        int[] nums2 = new int[n];

        for (int i = 0; i < m; i++) {
            nums1[i] = sc.nextInt();
        }

        for (int i = 0; i < n; i++) {
            nums2[i] = sc.nextInt();
        }

        Solution sol = new Solution();
        double median = sol.medianSortedArrays(nums1, nums2);

        System.out.printf("%.5f%n", median);

        sc.close();
    }
}
