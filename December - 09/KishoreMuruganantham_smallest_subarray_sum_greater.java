import java.util.Scanner;

public class KishoreMuruganantham_smallest_subarray_sum_greater {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        long x = sc.nextLong();

        int[] arr = new int[n];
        for (int i = 0; i < n; i++) {
            arr[i] = sc.nextInt();
        }

        int best = 0;
        long sum = 0;
        int left = 0;

        for (int right = 0; right < n; right++) {
            sum += arr[right];

            while (sum > x) {
                int len = right - left + 1;
                if (best == 0 || len < best) {
                    best = len;
                }
                sum -= arr[left];
                left++;
            }
        }

        System.out.println(best);
        sc.close();
    }
}
