import java.util.*;

public class Main {
    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int x = sc.nextInt();

        int[] arr = new int[n];

        for (int i = 0; i < n; i++) {
            arr[i] = sc.nextInt();
        }

        int start = 0;
        long sum = 0;
        int minLength = n + 1;

        for (int end = 0; end < n; end++) {

            sum = sum + arr[end];

            while (sum > x) {

                int length = end - start + 1;

                if (length < minLength) {
                    minLength = length;
                }

                sum = sum - arr[start];
                start++;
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
