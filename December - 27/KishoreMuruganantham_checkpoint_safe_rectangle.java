import java.util.*;

public class KishoreMuruganantham_checkpoint_safe_rectangle {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        int p = sc.nextInt();
        long[] h = new long[n];
        long[] w = new long[n];
        for (int i = 0; i < n; i++) {
            h[i] = sc.nextLong();
        }
        for (int i = 0; i < n; i++) {
            w[i] = sc.nextLong();
        }

        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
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
            left[i] = (top >= 0) ? stack[top] + 1 : 0;
            stack[++top] = i;
        }

        top = -1;
        for (int i = n - 1; i >= 0; i--) {
            while (top >= 0 && h[stack[top]] >= h[i]) {
                top--;
            }
            right[i] = (top >= 0) ? stack[top] - 1 : n - 1;
            stack[++top] = i;
        }

        long best = 0;
        for (int i = 0; i < n; i++) {
            if (left[i] <= p && p <= right[i]) {
                long area = h[i] * (prefix[right[i] + 1] - prefix[left[i]]);
                if (area > best) {
                    best = area;
                }
            }
        }
        System.out.println(best);
    }
}
