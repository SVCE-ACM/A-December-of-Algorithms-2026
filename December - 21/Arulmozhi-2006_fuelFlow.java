import java.util.*;

class Solution {
    public long fuelFlow(int[] nums, int k) {
        long count = 0;
        long sum = 0;
        HashMap<Long, Long> map = new HashMap<>();
        map.put(0L, 1L);
        for (int i = 0; i < nums.length; i++) {
            sum += nums[i];
            long rem = sum - k;
            if (map.containsKey(rem)) {
                count += map.get(rem);
            }
            map.put(sum, map.getOrDefault(sum, 0L) + 1);
        }
        return count;
    }
}

class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        int k = sc.nextInt();
        int[] nums = new int[n];
        for (int i = 0; i < n; i++) {
            nums[i] = sc.nextInt();
        }
        Solution sol = new Solution();
        System.out.println(sol.fuelFlow(nums, k));
        sc.close();
    }
}
