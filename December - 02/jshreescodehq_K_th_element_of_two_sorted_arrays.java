import java.util.Scanner;

public class KthElement {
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

        for (int j = 0; j < m; j++) {
            b[j] = sc.nextInt();
        }

        int i = 0;
        int j = 0;
        int count = 0;
        int answer = 0;

        while (count < k) {

            if (i < n && j < m) {

                if (a[i] < b[j]) {
                    answer = a[i];
                    i++;
                } else {
                    answer = b[j];
                    j++;
                }

            } else if (i < n) {
                answer = a[i];
                i++;
            } else {
                answer = b[j];
                j++;
            }

            count++;
        }

        System.out.println(answer);

        sc.close();
    }
}
