
import java.util.*;

public class MaintenanceWindows {

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();

        int[][] intervals = new int[n][2];

        for (int i = 0; i < n; i++) {
            intervals[i][0] = sc.nextInt();
            intervals[i][1] = sc.nextInt();
        }

        Arrays.sort(intervals, (a, b) ->
            Integer.compare(a[0], b[0])
        );

        int mergedCount = 0;
        long totalHours = 0;

        int currentStart = intervals[0][0];
        int currentEnd = intervals[0][1];

        for (int i = 1; i < n; i++) {

            int start = intervals[i][0];
            int end = intervals[i][1];

            if (start <= currentEnd) {
                currentEnd = Math.max(currentEnd, end);
            } else {
                mergedCount++;
                totalHours += (long) currentEnd - currentStart + 1;

                currentStart = start;
                currentEnd = end;
            }
        }

        mergedCount++;
        totalHours += (long) currentEnd - currentStart + 1;

        System.out.println(mergedCount + " " + totalHours);

        sc.close();
    }
}
