import java.util.*;

class Main {
   public static void sortByLength(String[] arr) {
      Arrays.sort(arr, (a, b) -> a.length() - b.length());
   }
   public static void main(String[] args) {
      Scanner sc=new Scanner(System.in);
      int n=sc.nextInt();
      String[] arr=new String[n];
      for(int i=0;i<n;i++) arr[i]=sc.next();
      sortByLength(arr);
      for (int i = 0; i < n; i++) System.out.print(arr[i]+(i==n-1?"":" "));
      sc.close();
   }
}