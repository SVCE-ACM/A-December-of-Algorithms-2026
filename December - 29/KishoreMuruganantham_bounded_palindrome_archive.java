import java.util.*;

public class KishoreMuruganantham_bounded_palindrome_archive {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        String s = sc.next();
        int limit = sc.nextInt();
        int n = s.length();

        boolean[][] isPal = new boolean[n][n];
        for (int i = n - 1; i >= 0; i--) {
            for (int j = i; j < n; j++) {
                if (s.charAt(i) == s.charAt(j) && (j - i < 2 || isPal[i + 1][j - 1])) {
                    isPal[i][j] = true;
                }
            }
        }

        long MOD = 1000000007L;
        long[] dp = new long[n + 1];
        long[] cnt = new long[n + 1];
        dp[0] = 0;
        cnt[0] = 1;

        for (int i = 1; i <= n; i++) {
            dp[i] = Long.MAX_VALUE;
            cnt[i] = 0;
            int from = Math.max(0, i - limit);
            for (int j = from; j < i; j++) {
                if (dp[j] == Long.MAX_VALUE || !isPal[j][i - 1]) {
                    continue;
                }
                long cand = dp[j] + 1;
                if (cand < dp[i]) {
                    dp[i] = cand;
                    cnt[i] = cnt[j];
                } else if (cand == dp[i]) {
                    cnt[i] = (cnt[i] + cnt[j]) % MOD;
                }
            }
        }

        System.out.println(dp[n] + " " + cnt[n]);
    }
}
