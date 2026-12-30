import java.util.*;

public class KishoreMuruganantham_max_path_sum_binary_tree {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        long[] tokens = new long[n];
        for (int i = 0; i < n; i++) {
            tokens[i] = sc.nextLong();
        }

        long[] val = new long[n];
        int[] left = new int[n];
        int[] right = new int[n];
        Arrays.fill(left, -1);
        Arrays.fill(right, -1);
        int nodeCount = 0;

        val[0] = tokens[0];
        nodeCount = 1;
        ArrayDeque<Integer> queue = new ArrayDeque<>();
        queue.add(0);
        int t = 1;

        while (!queue.isEmpty() && t < n) {
            int node = queue.poll();
            long tok = tokens[t++];
            if (tok != -1) {
                int child = nodeCount++;
                val[child] = tok;
                left[node] = child;
                queue.add(child);
            }
            if (t < n) {
                tok = tokens[t++];
                if (tok != -1) {
                    int child = nodeCount++;
                    val[child] = tok;
                    right[node] = child;
                    queue.add(child);
                }
            }
        }

        long[] gain = new long[nodeCount];
        long best = Long.MIN_VALUE;
        int[] stackNode = new int[2 * nodeCount + 2];
        boolean[] stackVisited = new boolean[2 * nodeCount + 2];
        int top = -1;

        top++;
        stackNode[top] = 0;
        stackVisited[top] = false;

        while (top >= 0) {
            int node = stackNode[top];
            boolean visited = stackVisited[top];
            top--;

            if (visited) {
                long gl = 0, gr = 0;
                if (left[node] != -1 && gain[left[node]] > 0) {
                    gl = gain[left[node]];
                }
                if (right[node] != -1 && gain[right[node]] > 0) {
                    gr = gain[right[node]];
                }
                long through = val[node] + gl + gr;
                if (through > best) {
                    best = through;
                }
                gain[node] = val[node] + Math.max(gl, gr);
            } else {
                top++;
                stackNode[top] = node;
                stackVisited[top] = true;
                if (right[node] != -1) {
                    top++;
                    stackNode[top] = right[node];
                    stackVisited[top] = false;
                }
                if (left[node] != -1) {
                    top++;
                    stackNode[top] = left[node];
                    stackVisited[top] = false;
                }
            }
        }

        System.out.println(best);
    }
}
