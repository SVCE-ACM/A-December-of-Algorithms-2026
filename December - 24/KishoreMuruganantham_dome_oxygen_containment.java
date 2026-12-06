import java.util.Comparator;
import java.util.PriorityQueue;
import java.util.Scanner;

public class KishoreMuruganantham_dome_oxygen_containment {
    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);
        int m = in.nextInt();
        int n = in.nextInt();
        int[][] h = new int[m][n];
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                h[i][j] = in.nextInt();
            }
        }

        boolean[][] visited = new boolean[m][n];
        PriorityQueue<long[]> heap = new PriorityQueue<>(new Comparator<long[]>() {
            public int compare(long[] x, long[] y) {
                return Long.compare(x[0], y[0]);
            }
        });

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (i == 0 || i == m - 1 || j == 0 || j == n - 1) {
                    visited[i][j] = true;
                    heap.add(new long[]{h[i][j], i, j});
                }
            }
        }

        long trapped = 0;
        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};
        while (!heap.isEmpty()) {
            long[] cell = heap.remove();
            long wallH = cell[0];
            int r = (int) cell[1];
            int c = (int) cell[2];
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d];
                int nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    if (h[nr][nc] < wallH) {
                        trapped += wallH - h[nr][nc];
                    }
                    heap.add(new long[]{Math.max(wallH, h[nr][nc]), nr, nc});
                }
            }
        }

        System.out.println(trapped);
        in.close();
    }
}
