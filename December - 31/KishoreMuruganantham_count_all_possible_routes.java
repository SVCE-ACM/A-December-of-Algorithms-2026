import java.util.*;

public class KishoreMuruganantham_count_all_possible_routes {
    static final long MOD = 1000000007L;
    static long[][] memo;
    static long[] loc;
    static int finishCity;

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        loc = new long[n];
        for (int i = 0; i < n; i++) {
            loc[i] = sc.nextLong();
        }
        int start = sc.nextInt();
        finishCity = sc.nextInt();
        int fuel = sc.nextInt();

        memo = new long[n][fuel + 1];
        for (long[] row : memo) {
            Arrays.fill(row, -1);
        }

        System.out.println(count(start, fuel));
    }

    static long count(int city, int fuelLeft) {
        if (memo[city][fuelLeft] != -1) {
            return memo[city][fuelLeft];
        }
        long total = (city == finishCity) ? 1 : 0;
        for (int j = 0; j < loc.length; j++) {
            if (j == city) {
                continue;
            }
            long cost = Math.abs(loc[city] - loc[j]);
            if (cost <= fuelLeft) {
                total = (total + count(j, (int) (fuelLeft - cost))) % MOD;
            }
        }
        memo[city][fuelLeft] = total;
        return total;
    }
}
