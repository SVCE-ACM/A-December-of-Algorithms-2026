import java.util.*;

class Main {

    static class Node {
        int val;
        Node left, right;

        Node(int val) {
            this.val = val;
        }
    }

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();

        int[] arr = new int[n];

        for (int i = 0; i < n; i++) {
            arr[i] = sc.nextInt();
        }

        // Build binary tree
        Node root = null;

        if (n > 0 && arr[0] != -1) {

            root = new Node(arr[0]);

            Queue<Node> queue = new LinkedList<>();
            queue.offer(root);

            int i = 1;

            while (i < n && !queue.isEmpty()) {

                Node current = queue.poll();

                // Left child
                if (i < n && arr[i] != -1) {
                    current.left = new Node(arr[i]);
                    queue.offer(current.left);
                }
                i++;

                // Right child
                if (i < n && arr[i] != -1) {
                    current.right = new Node(arr[i]);
                    queue.offer(current.right);
                }
                i++;
            }
        }

        // Iterative postorder traversal
        HashMap<Node, Integer> gain = new HashMap<>();

        Stack<Node> stack = new Stack<>();
        Stack<Node> order = new Stack<>();

        stack.push(root);

        while (!stack.isEmpty()) {

            Node current = stack.pop();

            order.push(current);

            if (current.left != null) {
                stack.push(current.left);
            }

            if (current.right != null) {
                stack.push(current.right);
            }
        }

        int maxSum = Integer.MIN_VALUE;

        while (!order.isEmpty()) {

            Node current = order.pop();

            int leftGain = 0;
            int rightGain = 0;

            if (current.left != null) {
                leftGain = Math.max(0, gain.get(current.left));
            }

            if (current.right != null) {
                rightGain = Math.max(0, gain.get(current.right));
            }

            // Maximum path passing through current node
            int pathSum = current.val + leftGain + rightGain;

            maxSum = Math.max(maxSum, pathSum);

            // Maximum gain returned to parent
            int currentGain = current.val +
                              Math.max(leftGain, rightGain);

            gain.put(current, currentGain);
        }

        System.out.println(maxSum);

        sc.close();
    }
}
