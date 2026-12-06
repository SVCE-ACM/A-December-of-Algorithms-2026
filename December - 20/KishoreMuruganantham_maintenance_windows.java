import java.util.Arrays;
import java.util.Comparator;
import java.util.Scanner;

public class KishoreMuruganantham_maintenance_windows {
    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);
        int n = in.nextInt();
        final long[] l = new long[n];
        final long[] r = new long[n];
        Integer[] idx = new Integer[n];
        for (int i = 0; i < n; i++) {
            l[i] = in.nextLong();
            r[i] = in.nextLong();
            idx[i] = i;
        }
        Arrays.sort(idx, new Comparator<Integer>() {
            public int compare(Integer x, Integer y) {
                return Long.compare(l[x], l[y]);
            }
        });

        long count = 0;
        long totalHours = 0;
        long curL = 0;
        long curR = 0;
        for (int k = 0; k < n; k++) {
            int i = idx[k];
            if (count == 0 || l[i] > curR) {
                if (count > 0) {
                    totalHours += curR - curL + 1;
                }
                count++;
                curL = l[i];
                curR = r[i];
            } else {
                if (r[i] > curR) {
                    curR = r[i];
                }
            }
        }
        if (count > 0) {
            totalHours += curR - curL + 1;
        }

        System.out.println(count + " " + totalHours);
        in.close();
    }
}
