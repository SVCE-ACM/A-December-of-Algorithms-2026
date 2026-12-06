import java.util.HashMap;
import java.util.Map;
import java.util.Scanner;

public class KishoreMuruganantham_fuel_flow_intervals {
    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);
        int n = in.nextInt();
        long k = in.nextLong();
        long[] x = new long[n];
        for (int i = 0; i < n; i++) {
            x[i] = in.nextLong();
        }

        Map<Long, Long> prefixCount = new HashMap<>();
        prefixCount.put(0L, 1L);

        long count = 0;
        long prefix = 0;
        for (int i = 0; i < n; i++) {
            prefix += x[i];
            Long need = prefix - k;
            Long seen = prefixCount.get(need);
            if (seen != null) {
                count += seen;
            }
            Long old = prefixCount.get(prefix);
            if (old == null) {
                prefixCount.put(prefix, 1L);
            } else {
                prefixCount.put(prefix, old + 1);
            }
        }

        System.out.println(count);
        in.close();
    }
}
