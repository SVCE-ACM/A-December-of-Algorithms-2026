import java.util.*;

class Solution {
    public void maintenanceWindows(int[][] intervals) {
        Arrays.sort(intervals, (a, b) -> Integer.compare(a[0], b[0]));
        List<int[]> result = new ArrayList<>();
        result.add(intervals[0]);
        for(int i = 1; i < intervals.length; i++) {
            int[] last = result.get(result.size() - 1),current = intervals[i];
            if(last[1] >= current[0]) {
                last[1] = Math.max(last[1], current[1]);
            }
            else {
                result.add(current);
            }
        }
        int count = result.size();
        long hours = 0;

        for(int[] interval : result) {
            hours += (long)interval[1] - interval[0] + 1;
        }

        System.out.println(count + " " + hours);
    }
}

class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        int[][] intervals = new int[n][2];
        for(int i = 0; i < n; i++) {
            intervals[i][0] = sc.nextInt();
            intervals[i][1] = sc.nextInt();
        }
        Solution obj = new Solution();
        obj.maintenanceWindows(intervals);
        sc.close();
    }
}
