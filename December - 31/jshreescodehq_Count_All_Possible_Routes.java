import java.util.*;

class Main {

    static final int MOD = 1_000_000_007;

    static int[] locations;
    static int finish;

    static long[][] dp;
    static boolean[][] visited;

    static long countRoutes(int city, int fuel) {

        // Return previously calculated result
        if (visited[city][fuel]) {
            return dp[city][fuel];
        }

        visited[city][fuel] = true;

        long ways = 0;

        // Reaching the destination counts as one route
        if (city == finish) {
            ways = 1;
        }

        // Try travelling to every other city
        for (int next = 0; next < locations.length; next++) {

            if (next == city) {
                continue;
            }

            int cost = Math.abs(
                locations[city] - locations[next]
            );

            if (cost <= fuel) {

                ways = (ways +
                    countRoutes(next, fuel - cost)) % MOD;
            }
        }

        dp[city][fuel] = ways;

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
        finish = sc.nextInt();
        int fuel = sc.nextInt();

        dp = new long[n][fuel + 1];
        visited = new boolean[n][fuel + 1];

        System.out.println(countRoutes(start, fuel));

        sc.close();
    }
}
