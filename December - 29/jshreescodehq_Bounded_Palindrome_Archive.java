import java.util.*;

class Main {

    static final int MOD = 1_000_000_007;

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        String s = sc.next();
        int L = sc.nextInt();

        int n = s.length();

        // Step 1: Precompute palindromes
        boolean[][] palindrome = new boolean[n][n];

        for (int i = n - 1; i >= 0; i--) {

            for (int j = i; j < n; j++) {

                if (s.charAt(i) == s.charAt(j)) {

                    if (j - i < 2 ||
                        palindrome[i + 1][j - 1]) {

                        palindrome[i][j] = true;
                    }
                }
            }
        }

        // Step 2: DP for minimum segments and ways
        int[] dp = new int[n + 1];
        long[] ways = new long[n + 1];

        Arrays.fill(dp, Integer.MAX_VALUE);

        dp[0] = 0;
        ways[0] = 1;

        for (int i = 1; i <= n; i++) {

            for (int j = Math.max(0, i - L); j < i; j++) {

                if (palindrome[j][i - 1]) {

                    int candidate = dp[j] + 1;

                    if (candidate < dp[i]) {

                        dp[i] = candidate;
                        ways[i] = ways[j];

                    } else if (candidate == dp[i]) {

                        ways[i] = (ways[i] + ways[j]) % MOD;
                    }
                }
            }
        }

        System.out.println(dp[n] + " " + ways[n]);

        sc.close();
    }
}
