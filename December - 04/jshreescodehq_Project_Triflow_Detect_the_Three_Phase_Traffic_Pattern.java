import java.util.Scanner;

public class TrionicArray {
    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int[] a = new int[n];

        for (int i = 0; i < n; i++) {
            a[i] = sc.nextInt();
        }

        int i = 0;

        // Phase 1: Increasing
        while (i + 1 < n && a[i] < a[i + 1]) {
            i++;
        }

        // At least one increasing step is required
        if (i == 0) {
            System.out.println(false);
            return;
        }

        // Phase 2: Decreasing
        int peak = i;

        while (i + 1 < n && a[i] > a[i + 1]) {
            i++;
        }

        // At least one decreasing step is required
        if (i == peak) {
            System.out.println(false);
            return;
        }

        // Phase 3: Increasing
        int valley = i;

        while (i + 1 < n && a[i] < a[i + 1]) {
            i++;
        }

        // Check third phase and end of array
        if (i > valley && i == n - 1) {
            System.out.println(true);
        } else {
            System.out.println(false);
        }

        sc.close();
    }
}
