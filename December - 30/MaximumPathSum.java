
import java.util.*;

public class MaximumPathSum {

    static class Node {
        int val;
        Node left, right;
        long gain;

        Node(int val) {
            this.val = val;
        }
    }

    static class Frame {
        Node node;
        boolean visited;

        Frame(Node node, boolean visited) {
            this.node = node;
            this.visited = visited;
        }
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();

        int[] values = new int[n];

        for (int i = 0; i < n; i++) {
            values[i] = sc.nextInt();
        }

        if (values[0] == -1) {
            sc.close();
            return;
        }

        Node root = new Node(values[0]);

        Queue<Node> queue = new LinkedList<>();
        queue.offer(root);

        int index = 1;

        while (!queue.isEmpty() && index < n) {

            Node current = queue.poll();

            // Left child
            if (index < n) {
                int value = values[index++];

                if (value != -1) {
                    current.left = new Node(value);
                    queue.offer(current.left);
                }
            }

            // Right child
            if (index < n) {
                int value = values[index++];

                if (value != -1) {
                    current.right = new Node(value);
                    queue.offer(current.right);
                }
            }
        }

        long maxSum = Long.MIN_VALUE;

        Deque<Frame> stack = new ArrayDeque<>();
        stack.push(new Frame(root, false));

        while (!stack.isEmpty()) {

            Frame frame = stack.pop();
            Node node = frame.node;

            if (!frame.visited) {

                stack.push(new Frame(node, true));

                if (node.right != null) {
                    stack.push(new Frame(node.right, false));
                }

                if (node.left != null) {
                    stack.push(new Frame(node.left, false));
                }

            } else {

                long leftGain = node.left == null ?
                    0 : Math.max(0L, node.left.gain);

                long rightGain = node.right == null ?
                    0 : Math.max(0L, node.right.gain);

                long pathSum = node.val + leftGain + rightGain;

                maxSum = Math.max(maxSum, pathSum);

                node.gain = node.val +
                    Math.max(leftGain, rightGain);
            }
        }

        System.out.println(maxSum);

        sc.close();
    }
}
