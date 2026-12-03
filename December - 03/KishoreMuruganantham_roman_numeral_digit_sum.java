import java.util.Scanner;

public class KishoreMuruganantham_roman_numeral_digit_sum {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        String s = sc.next();

        int value = 0;
        for (int i = 0; i < s.length(); i++) {
            int cur = romanValue(s.charAt(i));
            if (i + 1 < s.length() && cur < romanValue(s.charAt(i + 1))) {
                value -= cur;
            } else {
                value += cur;
            }
        }

        int digitSum = 0;
        String digits = Integer.toString(value);
        for (int i = 0; i < digits.length(); i++) {
            digitSum += digits.charAt(i) - '0';
        }

        System.out.println(value + " " + digitSum);
        sc.close();
    }

    static int romanValue(char c) {
        if (c == 'I') return 1;
        if (c == 'V') return 5;
        if (c == 'X') return 10;
        if (c == 'L') return 50;
        if (c == 'C') return 100;
        if (c == 'D') return 500;
        return 1000;
    }
}
