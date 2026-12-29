
import java.util.Scanner;
import java.util.Arrays;

public class CargoBalanceTriples {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int[] arr = new int[n];

        for (int i = 0; i < n; i++) {
            arr[i] = sc.nextInt();
        }

        Arrays.sort(arr);

        int count = 0;

        for (int i = 0; i < n - 2; i++) {

            if (i > 0 && arr[i] == arr[i - 1]) {
                continue;
            }

            int left = i + 1;
            int right = n - 1;

            while (left < right) {
                long sum = (long) arr[i] + arr[left] + arr[right];

                if (sum == 0) {
                    count++;

                    int leftValue = arr[left];
                    int rightValue = arr[right];

                    while (left < right &&
                           arr[left] == leftValue) {
                        left++;
                    }

                    while (left < right &&
                           arr[right] == rightValue) {
                        right--;
                    }

                } else if (sum < 0) {
                    left++;
                } else {
                    right--;
                }
            }
        }

        System.out.println(count);

        sc.close();
    }
}
