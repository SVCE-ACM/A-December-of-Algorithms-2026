
import java.util.Scanner;

public class SmartCampusResourceTracker {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();

        long sum = 0;

        for (int i = 0; i < n; i++) {
            int num = sc.nextInt();

            sum += num;

            System.out.print(sum);

            if (i < n - 1) {
                System.out.print(" ");
            }
        }

        System.out.println();
        sc.close();
    }
}
