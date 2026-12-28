import java.util.*;

public class Main {
    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int m = sc.nextInt();

        int[] order = new int[n];
        int[] friends = new int[m];

        for (int i = 0; i < n; i++) {
            order[i] = sc.nextInt();
        }

        for (int i = 0; i < m; i++) {
            friends[i] = sc.nextInt();
        }

        int[] result = new int[m];
        int k = 0;

        for (int i = 0; i < n; i++) {

            for (int j = 0; j < m; j++) {

                if (order[i] == friends[j]) {
                    result[k] = order[i];
                    k++;
                    break;
                }
            }
        }

        for (int i = 0; i < k; i++) {
            System.out.print(result[i] + " ");
        }

        sc.close();
    }
}
