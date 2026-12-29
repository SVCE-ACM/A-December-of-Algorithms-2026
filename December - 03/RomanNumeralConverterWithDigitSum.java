
import java.util.Scanner;

public class RomanNumeralConverterWithDigitSum {

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        String s = sc.nextLine();

        int number = 0;

        for (int i = 0; i < s.length(); i++) {

            int current = getValue(s.charAt(i));

            if (i + 1 < s.length() &&
                current < getValue(s.charAt(i + 1))) {

                number -= current;

            } else {

                number += current;
            }
        }

        int temp = number;
        int digitSum = 0;

        while (temp > 0) {
            digitSum += temp % 10;
            temp /= 10;
        }

        System.out.println(number + " " + digitSum);

        sc.close();
    }

    static int getValue(char ch) {

        switch (ch) {
            case 'I': return 1;
            case 'V': return 5;
            case 'X': return 10;
            case 'L': return 50;
            case 'C': return 100;
            case 'D': return 500;
            case 'M': return 1000;
            default: return 0;
        }
    }
}
