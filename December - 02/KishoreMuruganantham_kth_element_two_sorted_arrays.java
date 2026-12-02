import java.util.Scanner;

public class KishoreMuruganantham_kth_element_two_sorted_arrays {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        int m = sc.nextInt();
        int k = sc.nextInt();

        int[] a = new int[n];
        for (int i = 0; i < n; i++) {
            a[i] = sc.nextInt();
        }
        int[] b = new int[m];
        for (int i = 0; i < m; i++) {
            b[i] = sc.nextInt();
        }

        int i = 0, j = 0;
        long answer = 0;
        for (int pos = 0; pos < k; pos++) {
            if (j >= m || (i < n && a[i] <= b[j])) {
                answer = a[i];
                i++;
            } else {
                answer = b[j];
                j++;
            }
        }
        System.out.println(answer);
        sc.close();
    }
}
