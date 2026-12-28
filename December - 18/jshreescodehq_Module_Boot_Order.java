import java.util.*;

class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int m = sc.nextInt();

        ArrayList<ArrayList<Integer>> graph = new ArrayList<>();

        for (int i = 0; i < n; i++) {
            graph.add(new ArrayList<>());
        }

        int[] indegree = new int[n];

        // Build graph and calculate indegree
        for (int i = 0; i < m; i++) {
            int a = sc.nextInt();
            int b = sc.nextInt();

            graph.get(a).add(b);
            indegree[b]++;
        }

        // Min Heap
        PriorityQueue<Integer> pq = new PriorityQueue<>();

        // Add all modules with indegree 0
        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                pq.add(i);
            }
        }

        ArrayList<Integer> result = new ArrayList<>();

        // Kahn's Algorithm
        while (!pq.isEmpty()) {

            int current = pq.poll();

            result.add(current);

            // Visit neighbouring modules
            for (int neighbour : graph.get(current)) {

                indegree[neighbour]--;

                if (indegree[neighbour] == 0) {
                    pq.add(neighbour);
                }
            }
        }

        // Check for cycle
        if (result.size() != n) {
            System.out.println(-1);
        } else {
            for (int module : result) {
                System.out.print(module + " ");
            }
        }

        sc.close();
    }
}
