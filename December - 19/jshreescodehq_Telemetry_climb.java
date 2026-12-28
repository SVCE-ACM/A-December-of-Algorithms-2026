import java.util.*;

class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();

        int[] arr = new int[n];

        for (int i = 0; i < n; i++) {
            arr[i] = sc.nextInt();
        }

        int[] dp = new int[n];
        int[] count = new int[n];

        int MOD = 1000000007;

        // Initially, every element forms a subsequence of length 1
        for (int i = 0; i < n; i++) {
            dp[i] = 1;
            count[i] = 1;
        }

        // Find LIS ending at every index
        for (int i = 0; i < n; i++) {

            for (int j = 0; j < i; j++) {

                if (arr[j] < arr[i]) {

                    if (dp[j] + 1 > dp[i]) {

                        dp[i] = dp[j] + 1;
                        count[i] = count[j];

                    } else if (dp[j] + 1 == dp[i]) {

                        count[i] = (int)(
                            ((long) count[i] + count[j]) % MOD
                        );
                    }
                }
            }
        }

        int maxLength = 0;
        long totalCount = 0;

        // Find overall longest length
        for (int i = 0; i < n; i++) {
            maxLength = Math.max(maxLength, dp[i]);
        }

        // Count all subsequences having maximum length
        for (int i = 0; i < n; i++) {
            if (dp[i] == maxLength) {
                totalCount = (totalCount + count[i]) % MOD;
            }
        }

        System.out.println(maxLength + " " + totalCount);

        sc.close();
    }
}
