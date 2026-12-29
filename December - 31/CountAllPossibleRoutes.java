
import java.util.*;

public class CountAllPossibleRoutes {

    static final int MOD = 1000000007;

    static int[] locations;
    static long[][] memo;

    static long solve(int city, int finish, int fuel) {

        if (memo[city][fuel] != -1) {
            return memo[city][fuel];
        }

        long ways = (city == finish) ? 1 : 0;

        for (int next = 0; next < locations.length; next++) {

            if (next == city) {
                continue;
            }

            int cost = Math.abs(
                locations[city] - locations[next]
            );

            if (cost <= fuel) {

                ways = (ways +
                    solve(next, finish, fuel - cost)) % MOD;
            }
        }

        memo[city][fuel] = ways;

        return ways;
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();

        locations = new int[n];

        for (int i = 0; i < n; i++) {
            locations[i] = sc.nextInt();
        }

        int start = sc.nextInt();
        int finish = sc.nextInt();
        int fuel = sc.nextInt();

        memo = new long[n][fuel + 1];

        for (int i = 0; i < n; i++) {
            Arrays.fill(memo[i], -1);
        }

        System.out.println(solve(start, finish, fuel));

        sc.close();
    }
}
