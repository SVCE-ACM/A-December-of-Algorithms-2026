
import java.util.Scanner;

public class ValidPalindrome {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        String password = sc.nextLine();

        int left = 0;
        int right = password.length() - 1;

        boolean isPalindrome = true;

        while (left < right) {

            char a = password.charAt(left);
            char b = password.charAt(right);

            if (!Character.isLetterOrDigit(a)) {
                left++;
                continue;
            }

            if (!Character.isLetterOrDigit(b)) {
                right--;
                continue;
            }

            if (Character.toLowerCase(a) !=
                Character.toLowerCase(b)) {
                isPalindrome = false;
                break;
            }

            left++;
            right--;
        }

        System.out.println(isPalindrome);

        sc.close();
    }
}
