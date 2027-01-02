
import java.util.*;

class Solution {
   public int smallestSubWithSum(int[] arr, int x) {
      int start=0, sum=0, minLength=Integer.MAX_VALUE;
      for(int end=0;end<arr.length;end++) {
         sum+=arr[end];
         while(sum>x) {
            minLength=Math.min(minLength, end-start+1);
            sum-=arr[start];
            start++;
         }
      }
      return minLength == Integer.MAX_VALUE ? 0 : minLength;
   }
}

class Main {
   public static void main(String[] args) {
      Scanner sc=new Scanner(System.in);

        int n = sc.nextInt();
        int x = sc.nextInt();

        int[] arr = new int[n];

        for(int i = 0; i < n; i++) {
            arr[i] = sc.nextInt();
        }

        Solution obj = new Solution();
        System.out.println(obj.smallestSubWithSum(arr, x));

        sc.close();
    }
}