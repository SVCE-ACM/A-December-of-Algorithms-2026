import java.util.*;

class Main {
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

        int left = p;
        int right = p;

        long minHeight = h[p];
        long totalWidth = w[p];

        long maxArea = minHeight * totalWidth;

        while (left > 0 || right < n - 1) {

            if (left == 0) {
                right++;
            } 
            else if (right == n - 1) {
                left--;
            } 
            else if (h[left - 1] >= h[right + 1]) {
                left--;
            } 
            else {
                right++;
            }

            minHeight = Math.min(minHeight, 
                                 Math.min(h[left], h[right]));

            totalWidth += w[left] + (left == right ? 0 : 
                          (right > left ? w[right] : 0));

            long area = minHeight * totalWidth;

            maxArea = Math.max(maxArea, area);
        }

        System.out.println(maxArea);
        sc.close();
    }
}
