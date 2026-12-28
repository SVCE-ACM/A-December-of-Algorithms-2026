import java.util.*;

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

        // Always binary search on the smaller array
        if (m > n) {
            int[] temp = nums1;
            nums1 = nums2;
            nums2 = temp;

            int tempSize = m;
            m = n;
            n = tempSize;
        }

        int low = 0;
        int high = m;

        double median = 0;

        while (low <= high) {

            int partition1 = (low + high) / 2;
            int partition2 = (m + n + 1) / 2 - partition1;

            int maxLeft1 = (partition1 == 0)
                    ? Integer.MIN_VALUE : nums1[partition1 - 1];

            int minRight1 = (partition1 == m)
                    ? Integer.MAX_VALUE : nums1[partition1];

            int maxLeft2 = (partition2 == 0)
                    ? Integer.MIN_VALUE : nums2[partition2 - 1];

            int minRight2 = (partition2 == n)
                    ? Integer.MAX_VALUE : nums2[partition2];

            if (maxLeft1 <= minRight2 &&
                maxLeft2 <= minRight1) {

                if ((m + n) % 2 == 1) {
                    median = Math.max(maxLeft1, maxLeft2);
                } else {
                    median = (
                        Math.max(maxLeft1, maxLeft2) +
                        Math.min(minRight1, minRight2)
                    ) / 2.0;
                }

                break;
            }
            else if (maxLeft1 > minRight2) {
                high = partition1 - 1;
            }
            else {
                low = partition1 + 1;
            }
        }

        System.out.printf(Locale.US, "%.5f%n", median);

        sc.close();
    }
}
