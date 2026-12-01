import java.util.Scanner;

public class KishoreMuruganantham_snack_pair_counter {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        int[] points = new int[n];
        for (int i = 0; i < n; i++) {
            points[i] = sc.nextInt();
        }
        int target = sc.nextInt();

        int count = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 2; j < n; j++) {
                if (points[i] + points[j] == target) {
                    count++;
                }
            }
        }
        System.out.println(count);
        sc.close();
    }
}
