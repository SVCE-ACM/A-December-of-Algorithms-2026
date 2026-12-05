import java.util.HashMap;
import java.util.Scanner;

public class KishoreMuruganantham_two_sum_min_index_distance {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        long t = sc.nextLong();
        int d = sc.nextInt();

        long[] a = new long[n];
        for (int i = 0; i < n; i++) {
            a[i] = sc.nextLong();
        }

        HashMap<Long, Integer> smallestIndex = new HashMap<>();

        int foundI = -1, foundJ = -1;
        for (int j = 0; j < n; j++) {
            if (j - d >= 0) {
                long value = a[j - d];
                Integer old = smallestIndex.get(value);
                if (old == null || j - d < old) {
                    smallestIndex.put(value, j - d);
                }
            }
            long need = t - a[j];
            Integer i = smallestIndex.get(need);
            if (i != null) {
                foundI = i;
                foundJ = j;
                break;
            }
        }

        System.out.println(foundI + " " + foundJ);
        sc.close();
    }
}
