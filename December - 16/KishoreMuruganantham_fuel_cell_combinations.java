import java.util.Scanner;

public class KishoreMuruganantham_fuel_cell_combinations {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        int t = sc.nextInt();

        int[] coin = new int[n];
        for (int i = 0; i < n; i++) {
            coin[i] = sc.nextInt();
        }
        sc.close();

        int MOD = 1000000007;
        int INF = Integer.MAX_VALUE - 1;

        int[] minDp = new int[t + 1];
        minDp[0] = 0;
        for (int a = 1; a <= t; a++) {
            minDp[a] = INF;
        }
        for (int i = 0; i < n; i++) {
            for (int a = coin[i]; a <= t; a++) {
                if (minDp[a - coin[i]] + 1 < minDp[a]) {
                    minDp[a] = minDp[a - coin[i]] + 1;
                }
            }
        }

        long[] ways = new long[t + 1];
        ways[0] = 1;
        for (int i = 0; i < n; i++) {
            for (int a = coin[i]; a <= t; a++) {
                ways[a] = (ways[a] + ways[a - coin[i]]) % MOD;
            }
        }

        if (t == 0) {
            System.out.println("0 1");
        } else if (minDp[t] == INF) {
            System.out.println("-1 0");
        } else {
            System.out.println(minDp[t] + " " + ways[t]);
        }
    }
}
