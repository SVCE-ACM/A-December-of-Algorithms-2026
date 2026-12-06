import java.util.Locale;
import java.util.Scanner;

public class KishoreMuruganantham_median_two_sorted_arrays {
    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);
        int m = in.nextInt();
        int n = in.nextInt();
        int[] a = new int[m];
        int[] b = new int[n];
        for (int i = 0; i < m; i++) {
            a[i] = in.nextInt();
        }
        for (int i = 0; i < n; i++) {
            b[i] = in.nextInt();
        }

        double median = 0;
        if (m + n == 1) {
            median = (m == 1) ? a[0] : b[0];
        } else if (m == 0) {
            median = (n % 2 == 1) ? b[n / 2] : (b[n / 2 - 1] + b[n / 2]) / 2.0;
        } else if (n == 0) {
            median = (m % 2 == 1) ? a[m / 2] : (a[m / 2 - 1] + a[m / 2]) / 2.0;
        } else {
            if (m > n) {
                int[] tmp = a; a = b; b = tmp;
                int t = m; m = n; n = t;
            }
            int half = (m + n + 1) / 2;
            int lo = 0;
            int hi = m;
            while (lo <= hi) {
                int cutA = (lo + hi) / 2;
                int cutB = half - cutA;
                int aLeft  = (cutA == 0) ? Integer.MIN_VALUE : a[cutA - 1];
                int aRight = (cutA == m) ? Integer.MAX_VALUE : a[cutA];
                int bLeft  = (cutB == 0) ? Integer.MIN_VALUE : b[cutB - 1];
                int bRight = (cutB == n) ? Integer.MAX_VALUE : b[cutB];
                if (aLeft <= bRight && bLeft <= aRight) {
                    if ((m + n) % 2 == 1) {
                        median = Math.max(aLeft, bLeft);
                    } else {
                        int leftMax = Math.max(aLeft, bLeft);
                        int rightMin = Math.min(aRight, bRight);
                        median = (leftMax + rightMin) / 2.0;
                    }
                    break;
                } else if (aLeft > bRight) {
                    hi = cutA - 1;
                } else {
                    lo = cutA + 1;
                }
            }
        }

        System.out.println(String.format(Locale.US, "%.5f", median));
        in.close();
    }
}
