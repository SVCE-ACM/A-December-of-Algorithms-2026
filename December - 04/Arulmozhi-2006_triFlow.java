import java.util.*;

class Solution {
   public boolean triFlow(int n, int[] nums) {
      int phase=0;
      for(int i=0;i<n-1;i++) {
            if(nums[i]<nums[i+1] && phase==0) phase=1;
            if(nums[i]>nums[i+1] && phase==0) return false;
            if(nums[i]>nums[i+1] && phase==1) phase=2;
            if(nums[i]<nums[i+1] && phase==2) phase=3;
            if(nums[i]>nums[i+1] && phase==3) return false;
            if(nums[i]==nums[i+1]) return false;
      }
      return phase == 3;
    }
}

class Main {
   public static void main(String[] args) {
      Scanner sc=new Scanner(System.in);
      int n=sc.nextInt();
      int[] nums = new int[n];
      for(int i=0;i<n;i++) nums[i]=sc.nextInt();
      Solution obj=new Solution();
      System.out.println(obj.triFlow(n, nums));
      sc.close();
    }
}