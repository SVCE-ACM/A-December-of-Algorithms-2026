
import java.util.*;

public class TwoSumWithMinimumIndexDistance {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int target = sc.nextInt();
        int d = sc.nextInt();

        int[] arr = new int[n];

        for (int i = 0; i < n; i++) {
            arr[i] = sc.nextInt();
        }

        HashMap<Long, Integer> map = new HashMap<>();

        for (int j = d; j < n; j++) {

            int i = j - d;

            // Store the smallest eligible index
            map.putIfAbsent((long) arr[i], i);

            long needed = (long) target - arr[j];

            if (map.containsKey(needed)) {
                System.out.println(map.get(needed) + " " + j);
                sc.close();
                return;
            }
        }

        System.out.println("-1 -1");
        sc.close();
    }
}
