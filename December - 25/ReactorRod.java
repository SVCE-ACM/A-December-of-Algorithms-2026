
import java.util.*;

public class ReactorRod {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int L = sc.nextInt();
        int m = sc.nextInt();

        int[] cuts = new int[m + 2];

        cuts[0] = 0;
        cuts[m + 1] = L;

        for (int i = 1; i <= m; i++) {
            cuts[i] = sc.nextInt();
        }

        Arrays.sort(cuts);

        long[][] dp = new long[m + 2][m + 2];

        for (int len = 2; len < m + 2; len++) {

            for (int i = 0; i + len < m + 2; i++) {

                int j = i + len;

                dp[i][j] = Long.MAX_VALUE;

                long segmentLength = cuts[j] - cuts[i];
                long cuttingCost = segmentLength * segmentLength;

                for (int k = i + 1; k < j; k++) {

                    long cost = dp[i][k]
                              + dp[k][j]
                              + cuttingCost;

                    dp[i][j] = Math.min(dp[i][j], cost);
                }

                if (j == i + 1) {
                    dp[i][j] = 0;
                }
            }
        }

        System.out.println(dp[0][m + 1]);

        sc.close();
    }
}
