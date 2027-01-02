import java.util.*;

class Solution {
   public int[] restoreFriendsFinishingOrder(int[] order, int[] friends) {
      HashSet<Integer> hs=new HashSet<>();
      for(int friend : friends) hs.add(friend);
      ArrayList<Integer> list=new ArrayList<>();
      for(int id : order) {
         if(hs.contains(id)) list.add(id);
      }
      int[] result=new int[list.size()];
      for(int i=0;i<list.size();i++) result[i]=list.get(i);
      return result;
   }
}

class Main {
   public static void main(String[] args) {
      Scanner sc=new Scanner(System.in);
      int n=sc.nextInt(), m=sc.nextInt();
      int[] order=new int[n], friends=new int[m];
      for(int i=0;i<n;i++) order[i]=sc.nextInt();
      for(int i=0;i<m;i++) friends[i]=sc.nextInt();
      Solution obj=new Solution();
      int[] result=obj.restoreFriendsFinishingOrder(order, friends);
      for(int id : result) System.out.print(id + " ");
      sc.close();
    }
}
