import java.util.Scanner;

public class KishoreMuruganantham_running_sum_tracker {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        long[] running = new long[n];
        long sum = 0;
        for (int i = 0; i < n; i++) {
            sum += sc.nextInt();
            running[i] = sum;
        }

        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < n; i++) {
            if (i > 0) {
                sb.append(' ');
            }
            sb.append(running[i]);
        }
        System.out.println(sb.toString());
        sc.close();
    }
}
