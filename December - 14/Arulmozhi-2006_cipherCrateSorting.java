import java.util.*;

class Solution {
   public int[] cipherCrateSorting(String[] strs) {
      HashMap<String, List<String>> hm = new HashMap<>();
      for(int i=0;i<strs.length;i++) {
         char[] arr=strs[i].toCharArray();
         Arrays.sort(arr);
         String sorted = new String(arr);
         if(hm.containsKey(sorted)) hm.get(sorted).add(strs[i]); 
         else {
            List<String> list=new ArrayList<>();
            list.add(strs[i]);
            hm.put(sorted, list);
         }
      }
      int groups=hm.size(), maxSize=0;
      for(List<String> list : hm.values()) maxSize=Math.max(maxSize, list.size());

      return new int[]{groups, maxSize};
   }
}

class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        String[] strs = new String[n];

        for (int i = 0; i < n; i++) {
            strs[i] = sc.next();
        }

        Solution sol = new Solution();
        int[] result = sol.cipherCrateSorting(strs);

        System.out.println(result[0] + " " + result[1]);

        sc.close();
    }
}