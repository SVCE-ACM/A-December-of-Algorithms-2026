
import java.util.*;

class Solution {
   public int kthElement(int n, int m, int k, int[] a, int[] b) {
      int[] merge=new int[n+m];
      System.arraycopy(a, 0, merge, 0, n);
      System.arraycopy(b, 0, merge, n, m);
      Arrays.sort(merge);
      return merge[k-1];
   }
}

class Main {
   public static void main(String[] args) {
      Scanner sc=new Scanner(System.in);
      int n=sc.nextInt();
      int m=sc.nextInt();
      int k=sc.nextInt();
      int[] a=new int[n];
      int[] b=new int[m];
      for(int i=0;i<n;i++) a[i]=sc.nextInt();
      for(int i=0;i<m;i++) b[i]=sc.nextInt();
      Solution obj=new Solution();
      System.out.println(obj.kthElement(n, m, k, a, b));
      sc.close();
    }
}
