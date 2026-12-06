import java.util.Scanner;
import java.util.Arrays;

public class KishoreMuruganantham_cargo_balance_triples {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();

        long[] arr = new long[n];
        for (int i = 0; i < n; i++) {
            arr[i] = sc.nextLong();
        }
        sc.close();

        Arrays.sort(arr);
        long count = 0;

        for (int i = 0; i < n - 2; i++) {
            if (i > 0 && arr[i] == arr[i - 1]) {
                continue;
            }
            int j = i + 1;
            int k = n - 1;

            while (j < k) {
                long sum = arr[i] + arr[j] + arr[k];
                if (sum == 0) {
                    count++;
                    long vj = arr[j];
                    long vk = arr[k];
                    while (j < k && arr[j] == vj) {
                        j++;
                    }
                    while (j < k && arr[k] == vk) {
                        k--;
                    }
                } else if (sum < 0) {
                    j++;
                } else {
                    k--;
                }
            }
        }

        System.out.println(count);
    }
}
