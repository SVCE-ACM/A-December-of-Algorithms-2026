import java.util.*;

class Solution {
   public void telemetry(int[] nums) {
      int n = nums.length,MOD = 1000000007;
      int[] length = new int[n],count = new int[n];
      Arrays.fill(length, 1);
      Arrays.fill(count, 1);
        for(int i = 1; i < n; i++) {
            for(int j = 0; j < i; j++) {
                if(nums[i] > nums[j]) {
                    if(length[j] + 1 > length[i]) {
                        length[i] = length[j] + 1;
                        count[i] = count[j];
                    }
                    else if(length[j] + 1 == length[i]) {
                        count[i] = (int)((count[i] + (long)count[j]) % MOD);
                    }
                }
            }
        }
        int max = 0;
        for(int i = 0; i < n; i++) max = Math.max(max, length[i]);
        int ans = 0;

        for(int i = 0; i < n; i++) {
            if(length[i] == max) {
                ans = (int)((ans + (long)count[i]) % MOD);
            }
        }
        System.out.println(max + " " + ans);
    }
}

class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        int[] nums = new int[n];
        for(int i = 0; i < n; i++) {
            nums[i] = sc.nextInt();
        }
        Solution obj = new Solution();
        obj.telemetry(nums);
        sc.close();
    }
}
