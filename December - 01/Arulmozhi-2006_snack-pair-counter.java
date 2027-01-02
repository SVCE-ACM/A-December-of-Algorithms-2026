
import java.util.*;

class Solution {
   public int SnackPairCounter(int n, int[] points, int target) {
      int pairCount = 0;
      HashMap<Integer, Integer> hm = new HashMap<>();
      for(int j=0;j<points.length;j++) {
         if(j>=2) hm.put(points[j-2], hm.getOrDefault(points[j-2], 0)+1);
         int needed=target-points[j];
         if(hm.containsKey(needed)) pairCount += hm.get(needed);
      }
      return pairCount;
   }
}

class Main {
   public static void main(String[] args) {
      Scanner sc=new Scanner(System.in);
      int n=sc.nextInt();
      int[] points=new int[n];
      for(int i=0;i<n;i++) points[i] = sc.nextInt();
      int target=sc.nextInt();
      Solution obj=new Solution();
      System.out.println(obj.SnackPairCounter(n, points, target));
      sc.close();
   }
}
