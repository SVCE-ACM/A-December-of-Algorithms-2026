import java.util.*;

class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        long k = sc.nextLong();

        int[] arr = new int[n];

        for (int i = 0; i < n; i++) {
            arr[i] = sc.nextInt();
        }

        HashMap<Long, Long> map = new HashMap<>();

        long prefixSum = 0;
        long count = 0;

        map.put(0L, 1L);

        for (int i = 0; i < n; i++) {

            prefixSum += arr[i];

            long required = prefixSum - k;

            count += map.getOrDefault(required, 0L);

            map.put(prefixSum, map.getOrDefault(prefixSum, 0L) + 1);
        }

        System.out.println(count);

        sc.close();
    }
}
