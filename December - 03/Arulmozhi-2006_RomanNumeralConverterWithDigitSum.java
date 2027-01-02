
import java.util.*;

class Solution {
   public void romanToInt(String s) {
      Map<Character, Integer> rom=new HashMap<>();
      rom.put('I', 1);
      rom.put('V', 5);
      rom.put('X', 10);
      rom.put('L', 50);
      rom.put('C', 100);
      rom.put('D', 500);
      rom.put('M', 1000);
      int result=0, i=0;
      while(i<s.length()) {
         if(i+1<s.length() && rom.get(s.charAt(i))<rom.get(s.charAt(i+1))) {
            result+=rom.get(s.charAt(i+1))-rom.get(s.charAt(i));
            i+=2;
         } else {
              result += rom.get(s.charAt(i));
              i++;
           }
      }
      int sum=0, temp=result;
      while(temp>0) {
          sum+=temp%10;
          temp/=10;
      }
      System.out.println(result + " " + sum);
   }
}

class Main {
   public static void main(String[] args) {
      Scanner sc=new Scanner(System.in);
      String s=sc.next();
      Solution obj=new Solution();
      obj.romanToInt(s);
      sc.close();
   }
}
