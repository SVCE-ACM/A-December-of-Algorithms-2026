
import java.util.Scanner;
import java.util.Arrays;

public class FuelCellCombinations {

    static final int MOD = 1000000007;
    static final int INF = 1000000000;

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int target = sc.nextInt();

        int[] coins = new int[n];

        for (int i = 0; i < n; i++) {
            coins[i] = sc.nextInt();
        }

        int[] minCells = new int[target + 1];
        long[] ways = new long[target + 1];

        Arrays.fill(minCells, INF);

        minCells[0] = 0;
        ways[0] = 1;

        for (int coin : coins) {

            for (int j = coin; j <= target; j++) {

                // Count unordered combinations
                ways[j] = (ways[j] + ways[j - coin]) % MOD;

                // Find minimum number of cells
                if (minCells[j - coin] != INF) {
                    minCells[j] = Math.min(
                        minCells[j],
                        minCells[j - coin] + 1
                    );
                }
            }
        }

        if (minCells[target] == INF) {
            System.out.println("-1 0");
        } else {
            System.out.println(
                minCells[target] + " " + ways[target]
            );
        }

        sc.close();
    }
}
