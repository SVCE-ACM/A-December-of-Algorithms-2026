import java.util.Scanner;

public class KishoreMuruganantham_restore_finishing_order {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        int m = sc.nextInt();

        int[] order = new int[n];
        for (int i = 0; i < n; i++) {
            order[i] = sc.nextInt();
        }

        int[] friends = new int[m];
        for (int i = 0; i < m; i++) {
            friends[i] = sc.nextInt();
        }

        int[] pos = new int[m];
        for (int i = 0; i < m; i++) {
            pos[i] = 0;
            for (int j = 0; j < n; j++) {
                if (order[j] == friends[i]) {
                    pos[i] = j;
                    break;
                }
            }
        }

        for (int i = 0; i < m; i++) {
            int minIdx = i;
            for (int j = i + 1; j < m; j++) {
                if (pos[j] < pos[minIdx]) {
                    minIdx = j;
                }
            }
            int tF = friends[i]; friends[i] = friends[minIdx]; friends[minIdx] = tF;
            int tP = pos[i];     pos[i] = pos[minIdx];         pos[minIdx] = tP;
        }

        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < m; i++) {
            if (i > 0) sb.append(' ');
            sb.append(friends[i]);
        }
        System.out.println(sb);
        sc.close();
    }
}
