import java.util.*;

class Solution {
    static final int MOD = 1_000_000_007;
    static final int INF = Integer.MAX_VALUE;
    public int[] fuelCellCombinations(int[] coins, int T) {
        int[] minCoins = new int[T + 1], ways = new int[T + 1];
        Arrays.fill(minCoins, INF);
        minCoins[0] = 0;
        ways[0] = 1;

        for (int coin : coins) {
            for (int i = coin; i <= T; i++) {
                if (minCoins[i - coin] != INF) {
                    minCoins[i] = Math.min(
                        minCoins[i],
                        1 + minCoins[i - coin]
                    );
                }
                ways[i] = (int)(
                    (ways[i] + (long) ways[i - coin]) % MOD
                );
            }
        }
        if (minCoins[T] == INF) {
            return new int[]{-1, 0};
        }
        return new int[]{minCoins[T], ways[T]};
    }
}

class Main {
    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        int N = sc.nextInt();
        int T = sc.nextInt();

        int[] coins = new int[N];

        for (int i = 0; i < N; i++) {
            coins[i] = sc.nextInt();
        }

        Solution sol = new Solution();

        int[] result = sol.fuelCellCombinations(coins, T);

        System.out.println(result[0] + " " + result[1]);

        sc.close();
    }
}
