import java.util.Scanner;

class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        String password = sc.nextLine();

        int left = 0;
        int right = password.length() - 1;

        while (left < right) {

            if (!Character.isLetterOrDigit(password.charAt(left))) {
                left++;
            }
            else if (!Character.isLetterOrDigit(password.charAt(right))) {
                right--;
            }
            else {
                char a = Character.toLowerCase(password.charAt(left));
                char b = Character.toLowerCase(password.charAt(right));

                if (a != b) {
                    System.out.println(false);
                    return;
                }

                left++;
                right--;
            }
        }

        System.out.println(true);
    }
}
