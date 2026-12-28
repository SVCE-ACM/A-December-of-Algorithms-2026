import java.util.*;

class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int t = sc.nextInt();

        int[] coins = new int[n];

        for (int i = 0; i < n; i++) {
            coins[i] = sc.nextInt();
        }

        int MOD = 1000000007;
        int INF = 1000000000;

        // DP for minimum number of cells
        int[] minDP = new int[t + 1];
        Arrays.fill(minDP, INF);
        minDP[0] = 0;

        for (int coin : coins) {
            for (int amount = coin; amount <= t; amount++) {
                if (minDP[amount - coin] != INF) {
                    minDP[amount] = Math.min(
                        minDP[amount],
                        minDP[amount - coin] + 1
                    );
                }
            }
        }

        // DP for counting unordered combinations
        long[] ways = new long[t + 1];
        ways[0] = 1;

        for (int coin : coins) {
            for (int amount = coin; amount <= t; amount++) {
                ways[amount] = (ways[amount] + ways[amount - coin]) % MOD;
            }
        }

        if (minDP[t] == INF) {
            System.out.println("-1 0");
        } else {
            System.out.println(minDP[t] + " " + ways[t]);
        }

        sc.close();
    }
}
