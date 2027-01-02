import java.util.*;

class Solution {
   public boolean validPalindrome(String s) {
      s=s.replaceAll("[^a-zA-Z0-9]", "").toLowerCase();
      String str=new StringBuilder(s).reverse().toString();
      return str.equals(s);
   }
}

class Main {
   public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        String password = sc.nextLine();

        Solution obj = new Solution();

        System.out.println(obj.validPalindrome(password));

        sc.close();
    }
}