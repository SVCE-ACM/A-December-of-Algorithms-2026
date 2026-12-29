
import java.util.Scanner;

public class KthElementOfTwoSortedArrays {
    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int m = sc.nextInt();
        int k = sc.nextInt();

        int[] a = new int[n];
        int[] b = new int[m];

        for (int i = 0; i < n; i++) {
            a[i] = sc.nextInt();
        }

        for (int i = 0; i < m; i++) {
            b[i] = sc.nextInt();
        }

        int i = 0, j = 0;
        int count = 0;
        int answer = 0;

        while (i < n && j < m && count < k) {
            if (a[i] <= b[j]) {
                answer = a[i++];
            } else {
                answer = b[j++];
            }
            count++;
        }

        while (count < k && i < n) {
            answer = a[i++];
            count++;
        }

        while (count < k && j < m) {
            answer = b[j++];
            count++;
        }

        System.out.println(answer);
        sc.close();
    }
}

