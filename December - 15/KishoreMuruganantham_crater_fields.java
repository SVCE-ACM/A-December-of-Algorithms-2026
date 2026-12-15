import java.util.Scanner;
import java.util.ArrayDeque;

public class KishoreMuruganantham_crater_fields {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int m = sc.nextInt();
        int n = sc.nextInt();

        int[][] grid = new int[m][n];
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                grid[i][j] = sc.nextInt();
            }
        }
        sc.close();

        boolean[][] visited = new boolean[m][n];
        int fields = 0;
        int maxArea = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && !visited[i][j]) {
                    fields++;
                    int area = bfs(grid, visited, m, n, i, j);
                    if (area > maxArea) {
                        maxArea = area;
                    }
                }
            }
        }

        System.out.println(fields + " " + maxArea);
    }

    static int bfs(int[][] grid, boolean[][] visited, int m, int n, int si, int sj) {
        ArrayDeque<int[]> queue = new ArrayDeque<int[]>();
        queue.add(new int[]{si, sj});
        visited[si][sj] = true;

        int area = 0;
        int[] di = {1, -1, 0, 0};
        int[] dj = {0, 0, 1, -1};

        while (!queue.isEmpty()) {
            int[] cell = queue.poll();
            area++;
            int ci = cell[0];
            int cj = cell[1];

            for (int d = 0; d < 4; d++) {
                int ni = ci + di[d];
                int nj = cj + dj[d];
                if (ni >= 0 && ni < m && nj >= 0 && nj < n
                        && grid[ni][nj] == 1 && !visited[ni][nj]) {
                    visited[ni][nj] = true;
                    queue.add(new int[]{ni, nj});
                }
            }
        }
        return area;
    }
}
