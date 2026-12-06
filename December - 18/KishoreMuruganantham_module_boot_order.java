import java.util.ArrayList;
import java.util.List;
import java.util.PriorityQueue;
import java.util.Scanner;

public class KishoreMuruganantham_module_boot_order {
    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);
        int n = in.nextInt();
        int m = in.nextInt();

        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            adj.add(new ArrayList<Integer>());
        }
        int[] indegree = new int[n];
        for (int e = 0; e < m; e++) {
            int a = in.nextInt();
            int b = in.nextInt();
            adj.get(a).add(b);
            indegree[b]++;
        }

        PriorityQueue<Integer> heap = new PriorityQueue<>();
        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                heap.add(i);
            }
        }

        int[] order = new int[n];
        int count = 0;
        while (!heap.isEmpty()) {
            int mod = heap.remove();
            order[count] = mod;
            count++;
            for (int next : adj.get(mod)) {
                indegree[next]--;
                if (indegree[next] == 0) {
                    heap.add(next);
                }
            }
        }

        if (count < n) {
            System.out.println(-1);
        } else {
            StringBuilder sb = new StringBuilder();
            for (int i = 0; i < n; i++) {
                if (i > 0) {
                    sb.append(' ');
                }
                sb.append(order[i]);
            }
            System.out.println(sb.toString());
        }
        in.close();
    }
}
