
import java.util.*;

public class TelemetryClimb {
    static final int MOD = 1000000007;

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();

        int[] arr = new int[n];
        int[] dp = new int[n];
        long[] count = new long[n];

        for (int i = 0; i < n; i++) {
            arr[i] = sc.nextInt();
            dp[i] = 1;
            count[i] = 1;
        }

        int maxLength = 1;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {

                if (arr[j] < arr[i]) {

                    if (dp[j] + 1 > dp[i]) {
                        dp[i] = dp[j] + 1;
                        count[i] = count[j];
                    }
                    else if (dp[j] + 1 == dp[i]) {
                        count[i] = (count[i] + count[j]) % MOD;
                    }
                }
            }

            maxLength = Math.max(maxLength, dp[i]);
        }

        long totalCount = 0;

        for (int i = 0; i < n; i++) {
            if (dp[i] == maxLength) {
                totalCount = (totalCount + count[i]) % MOD;
            }
        }

        System.out.println(maxLength + " " + totalCount);

        sc.close();
    }
}
