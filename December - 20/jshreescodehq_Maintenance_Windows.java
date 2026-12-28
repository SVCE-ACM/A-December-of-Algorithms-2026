import java.util.*;

class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();

        int[][] intervals = new int[n][2];

        // Read intervals
        for (int i = 0; i < n; i++) {
            intervals[i][0] = sc.nextInt();
            intervals[i][1] = sc.nextInt();
        }

        // Sort intervals by starting value
        Arrays.sort(intervals, (a, b) -> Integer.compare(a[0], b[0]));

        int count = 0;
        long totalHours = 0;

        int start = intervals[0][0];
        int end = intervals[0][1];

        // Merge overlapping intervals
        for (int i = 1; i < n; i++) {

            int currentStart = intervals[i][0];
            int currentEnd = intervals[i][1];

            if (currentStart <= end) {

                end = Math.max(end, currentEnd);

            } else {

                count++;
                totalHours += (long) end - start + 1;

                start = currentStart;
                end = currentEnd;
            }
        }

        // Add the final merged interval
        count++;
        totalHours += (long) end - start + 1;

        System.out.println(count + " " + totalHours);

        sc.close();
    }
}
