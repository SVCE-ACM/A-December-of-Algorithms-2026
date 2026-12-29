
import java.util.*;

public class BoundedPalindromeArchive {

    static final long MOD = 1000000007L;

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        String s = sc.next();
        int limit = sc.nextInt();

        int n = s.length();

        boolean[][] palindrome = new boolean[n][n];

        // Precompute palindromic substrings
        for (int len = 1; len <= n; len++) {
            for (int i = 0; i + len <= n; i++) {

                int j = i + len - 1;

                if (s.charAt(i) == s.charAt(j)) {
                    if (len <= 2 || palindrome[i + 1][j - 1]) {
                        palindrome[i][j] = true;
                    }
                }
            }
        }

        int[] dp = new int[n + 1];
        long[] ways = new long[n + 1];

        Arrays.fill(dp, Integer.MAX_VALUE);

        dp[0] = 0;
        ways[0] = 1;

        for (int i = 1; i <= n; i++) {

            int start = Math.max(0, i - limit);

            for (int j = start; j < i; j++) {

                if (palindrome[j][i - 1]) {

                    int newCount = dp[j] + 1;

                    if (newCount < dp[i]) {
                        dp[i] = newCount;
                        ways[i] = ways[j];
                    } else if (newCount == dp[i]) {
                        ways[i] = (ways[i] + ways[j]) % MOD;
                    }
                }
            }
        }

        System.out.println(dp[n] + " " + ways[n]);

        sc.close();
    }
}
