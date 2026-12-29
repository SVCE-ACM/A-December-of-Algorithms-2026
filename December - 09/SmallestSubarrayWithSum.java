
import java.util.Scanner;

public class SmallestSubarrayWithSum {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        long x = sc.nextLong();

        int[] arr = new int[n];

        for (int i = 0; i < n; i++) {
            arr[i] = sc.nextInt();
        }

        int left = 0;
        int minLength = n + 1;
        long sum = 0;

        for (int right = 0; right < n; right++) {
            sum += arr[right];

            while (sum > x) {
                minLength = Math.min(
                    minLength, right - left + 1
                );

                sum -= arr[left];
                left++;
            }
        }

        if (minLength == n + 1) {
            System.out.println(0);
        } else {
            System.out.println(minLength);
        }

        sc.close();
    }
}
