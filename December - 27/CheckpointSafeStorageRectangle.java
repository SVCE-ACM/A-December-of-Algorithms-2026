
import java.util.*;

public class CheckpointSafeStorageRectangle {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int p = sc.nextInt();

        long[] h = new long[n];
        long[] w = new long[n];
        long[] prefix = new long[n + 1];

        for (int i = 0; i < n; i++) {
            h[i] = sc.nextLong();
        }

        for (int i = 0; i < n; i++) {
            w[i] = sc.nextLong();
            prefix[i + 1] = prefix[i] + w[i];
        }

        int[] left = new int[n];
        int[] right = new int[n];
        int[] stack = new int[n];
        int top = -1;

        for (int i = 0; i < n; i++) {
            while (top >= 0 && h[stack[top]] >= h[i]) {
                top--;
            }
            left[i] = top == -1 ? 0 : stack[top] + 1;
            stack[++top] = i;
        }

        top = -1;

        for (int i = n - 1; i >= 0; i--) {
            while (top >= 0 && h[stack[top]] >= h[i]) {
                top--;
            }
            right[i] = top == -1 ? n - 1 : stack[top] - 1;
            stack[++top] = i;
        }

        long answer = 0;

        for (int i = 0; i < n; i++) {
            if (left[i] <= p && p <= right[i]) {
                long width = prefix[right[i] + 1] - prefix[left[i]];
                answer = Math.max(answer, h[i] * width);
            }
        }

        System.out.println(answer);
        sc.close();
    }
}
