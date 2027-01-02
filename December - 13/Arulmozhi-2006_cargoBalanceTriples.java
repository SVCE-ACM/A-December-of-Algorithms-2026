
import java.util.*;

class Solution {
   public int cargoBalanceTriples(int[] nums) {
      Arrays.sort(nums);
      int count=0;
      for(int i=0;i<nums.length-2;i++) {
         if(i>0 && nums[i]==nums[i-1]) continue;
         int left=i+1, right=nums.length-1;
         while(left<right) {
            int total=nums[i]+nums[left]+nums[right];
            if(total==0) {
               count++;
               left++;
               right--;
               while(left<right && nums[left]==nums[left-1]) left++;
               while(left<right && nums[right]==nums[right+1]) right--;
             }
             else if(total<0) left++;
             else right--;
         }
       }
   return count;
   }
}

class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int[] nums = new int[n];

        for (int i = 0; i < n; i++) {
            nums[i] = sc.nextInt();
        }

        Solution obj = new Solution();
        System.out.println(obj.cargoBalanceTriples(nums));

        sc.close();
    }
}
