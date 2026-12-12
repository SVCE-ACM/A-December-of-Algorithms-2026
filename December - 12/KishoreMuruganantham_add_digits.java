import java.util.Scanner;

public class KishoreMuruganantham_add_digits {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int num = sc.nextInt();
        sc.close();

        while (num >= 10) {
            int sum = 0;
            int t = num;
            while (t > 0) {
                sum += t % 10;
                t /= 10;
            }
            num = sum;
        }

        System.out.println(num);
    }
}
