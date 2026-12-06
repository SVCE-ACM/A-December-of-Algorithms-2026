import java.util.Scanner;

public class KishoreMuruganantham_valid_palindrome {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        String s = sc.nextLine();
        sc.close();

        int left = 0;
        int right = s.length() - 1;
        boolean ok = true;

        while (left < right) {
            while (left < right && !isAlnum(s.charAt(left))) {
                left++;
            }
            while (left < right && !isAlnum(s.charAt(right))) {
                right--;
            }
            if (left < right) {
                char a = toLower(s.charAt(left));
                char b = toLower(s.charAt(right));
                if (a != b) {
                    ok = false;
                    break;
                }
                left++;
                right--;
            }
        }

        System.out.println(ok);
    }

    static boolean isAlnum(char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
    }

    static char toLower(char c) {
        if (c >= 'A' && c <= 'Z') {
            return (char) (c + 32);
        }
        return c;
    }
}
