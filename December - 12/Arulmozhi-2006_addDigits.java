import java.util.*;

class Solution {
   public int addDigits(int num) {
      int sum=0;
      if(num<10) return num;
      else {
         while(num!=0) {
            int last=num % 10;
            sum+=last;
            num/=10;
         }
         return addDigits(sum);
      }
    }
}

class Main {
    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        int num = sc.nextInt();

        Solution obj = new Solution();

        System.out.println(obj.addDigits(num));

        sc.close();
    }
}