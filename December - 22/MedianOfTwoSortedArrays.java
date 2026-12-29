
import java.util.*;
import java.util.Locale;

public class MedianOfTwoSortedArrays {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int m = sc.nextInt();
        int n = sc.nextInt();

        int[] a = new int[m];
        int[] b = new int[n];

        for (int i = 0; i < m; i++) {
            a[i] = sc.nextInt();
        }

        for (int i = 0; i < n; i++) {
            b[i] = sc.nextInt();
        }

        if (m > n) {
            int[] temp = a;
            a = b;
            b = temp;
        }

        int left = 0;
        int right = a.length;
        int total = m + n;

        double median = 0;

        while (left <= right) {
            int i = left + (right - left) / 2;
            int j = (total + 1) / 2 - i;

            int leftA = (i == 0) ?
                Integer.MIN_VALUE : a[i - 1];

            int rightA = (i == a.length) ?
                Integer.MAX_VALUE : a[i];

            int leftB = (j == 0) ?
                Integer.MIN_VALUE : b[j - 1];

            int rightB = (j == b.length) ?
                Integer.MAX_VALUE : b[j];

            if (leftA <= rightB && leftB <= rightA) {

                if (total % 2 == 0) {
                    median = ((double) Math.max(leftA, leftB)
                            + Math.min(rightA, rightB)) / 2.0;
                } else {
                    median = Math.max(leftA, leftB);
                }

                break;

            } else if (leftA > rightB) {
                right = i - 1;
            } else {
                left = i + 1;
            }
        }

        System.out.printf(Locale.US, "%.5f%n", median);

        sc.close();
    }
}
