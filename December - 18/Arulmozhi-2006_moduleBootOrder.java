
import java.util.*;

class Solution {
    public int[] moduleBootOrder(int n, int[][] prerequisites) {
        HashMap<Integer, List<Integer>> adj = new HashMap<>();
        int[] indeg = new int[n];
        int[] result = new int[n];
        int idx = 0;
        for (int i = 0; i < prerequisites.length; i++) {
            int a = prerequisites[i][0];
            int b = prerequisites[i][1];
            adj.computeIfAbsent(a, k -> new ArrayList<>()).add(b);
            indeg[b]++;
        }
        PriorityQueue<Integer> queue = new PriorityQueue<>();
        for (int i = 0; i < n; i++) {
            if (indeg[i] == 0)
                queue.add(i);
        }
        while (!queue.isEmpty()) {
            int course = queue.poll();
            result[idx++] = course;

            if (adj.containsKey(course)) {
                for (int next : adj.get(course)) {
                    indeg[next]--;

                    if (indeg[next] == 0)
                        queue.add(next);
                }
            }
        }
        if (idx == n)
            return result;

        return new int[0];
    }
}

class Main {
    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int m = sc.nextInt();

        int[][] prerequisites = new int[m][2];

        for (int i = 0; i < m; i++) {
            prerequisites[i][0] = sc.nextInt();
            prerequisites[i][1] = sc.nextInt();
        }

        Solution sol = new Solution();
        int[] result = sol.moduleBootOrder(n, prerequisites);

        if (result.length == 0) {
            System.out.println(-1);
        } else {
            for (int i = 0; i < result.length; i++) {
                System.out.print(result[i] + " ");
            }
        }

        sc.close();
    }
}
