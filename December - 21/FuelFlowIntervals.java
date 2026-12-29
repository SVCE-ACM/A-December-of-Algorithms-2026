
import java.util.*;

public class FuelFlowIntervals {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        long k = sc.nextLong();

        HashMap<Long, Long> map = new HashMap<>();

        long prefixSum = 0;
        long answer = 0;

        map.put(0L, 1L);

        for (int i = 0; i < n; i++) {
            int x = sc.nextInt();

            prefixSum += x;

            long required = prefixSum - k;

            answer += map.getOrDefault(required, 0L);

            map.put(
                prefixSum,
                map.getOrDefault(prefixSum, 0L) + 1
            );
        }

        System.out.println(answer);

        sc.close();
    }
}
