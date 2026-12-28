import java.util.*;

public class KishoreMuruganantham_peak_window_baseline {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        int k = sc.nextInt();
        long[] a = new long[n];
        for (int i = 0; i < n; i++) {
            a[i] = sc.nextLong();
        }

        long[] sorted = a.clone();
        Arrays.sort(sorted);
        int m = 0;
        for (int i = 0; i < n; i++) {
            if (i == 0 || sorted[i] != sorted[m - 1]) {
                sorted[m++] = sorted[i];
            }
        }
        int[] comp = new int[n];
        for (int i = 0; i < n; i++) {
            int lo = 0, hi = m - 1;
            while (lo < hi) {
                int mid = (lo + hi) / 2;
                if (sorted[mid] < a[i]) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            comp[i] = lo;
        }

        int[] bit = new int[m + 1];
        int pow = 1;
        while (pow * 2 <= m) {
            pow *= 2;
        }

        for (int i = 0; i < k; i++) {
            update(bit, comp[i], 1, m);
        }

        int rank = (k + 1) / 2;
        long bestVal = Long.MIN_VALUE;
        int bestStart = -1;

        for (int start = 0; start + k <= n; start++) {
            long val = sorted[kth(bit, rank, pow, m)];
            if (val > bestVal) {
                bestVal = val;
                bestStart = start;
            }
            if (start + k < n) {
                update(bit, comp[start], -1, m);
                update(bit, comp[start + k], 1, m);
            }
        }

        System.out.println(bestVal + " " + bestStart);
    }

    static void update(int[] bit, int i, int delta, int size) {
        for (i++; i <= size; i += i & (-i)) {
            bit[i] += delta;
        }
    }

    static int kth(int[] bit, int rank, int pow, int size) {
        int pos = 0;
        int rem = rank;
        for (int step = pow; step > 0; step /= 2) {
            if (pos + step <= size && bit[pos + step] < rem) {
                pos += step;
                rem -= bit[pos];
            }
        }
        return pos;
    }
}
