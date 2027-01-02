import java.util.*;

class Main {
   public static void main(String[] args) {
      Scanner sc=new Scanner(System.in);
      int N=sc.nextInt(),T=sc.nextInt(),D=sc.nextInt();
      int[] A=new int[N];
      for(int i=0;i<N;i++) A[i]=sc.nextInt();
      Solution sol=new Solution();
      sol.twoSum(N, T, D, A);
      sc.close();
    }
}

class Solution {
   public void twoSum(int N, int T, int D, int[] A) {
      HashMap<Integer, Integer> hm=new HashMap<>();

        for(int j=D;j<N;j++) {
           int i=j-D,complement=T-A[j];
           hm.putIfAbsent(A[i], i);
           if(hm.containsKey(complement)) {
              System.out.println(hm.get(complement) + " " + j);
              return;
           }
        }
        System.out.println("-1 -1");
    }
}
