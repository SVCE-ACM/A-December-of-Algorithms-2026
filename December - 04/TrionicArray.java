
import java.util.Scanner;

public class TrionicArray {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int[] arr = new int[n];

        for (int i = 0; i < n; i++) {
            arr[i] = sc.nextInt();
        }

        int i = 0;

        // Phase 1: Increasing
        while (i < n - 1 && arr[i] < arr[i + 1]) {
            i++;
        }

        // Increasing phase must not be empty
        if (i == 0) {
            System.out.println(false);
            return;
        }

        // Phase 2: Decreasing
        int peak = i;

        while (i < n - 1 && arr[i] > arr[i + 1]) {
            i++;
        }

        // Decreasing phase must not be empty
        if (i == peak) {
            System.out.println(false);
            return;
        }

        // Phase 3: Increasing
        int valley = i;

        while (i < n - 1 && arr[i] < arr[i + 1]) {
            i++;
        }

        // Final phase must be non-empty
        if (i == valley) {
            System.out.println(false);
        } else {
            System.out.println(i == n - 1);
        }

        sc.close();
    }
}
