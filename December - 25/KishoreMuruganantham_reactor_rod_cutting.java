import java.util.*;

public class KishoreMuruganantham_reactor_rod_cutting {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        long L = sc.nextLong();
        int m = sc.nextInt();

        long[] pos = new long[m + 2];
        pos[0] = 0;
        for (int i = 1; i <= m; i++) {
            pos[i] = sc.nextLong();
        }
        pos[m + 1] = L;
        Arrays.sort(pos, 1, m + 1);

        int n = m + 2;
        long[][] dp = new long[n][n];

        for (int len = 2; len < n; len++) {
            for (int l = 0; l + len < n; l++) {
                int r = l + len;
                long segLen = pos[r] - pos[l];
                long cost = segLen * segLen;
                long best = Long.MAX_VALUE;
                for (int k = l + 1; k < r; k++) {
                    long cur = dp[l][k] + dp[k][r] + cost;
                    if (cur < best) {
                        best = cur;
                    }
                }
                dp[l][r] = best;
            }
        }

        System.out.println(dp[0][n - 1]);
    }
}
