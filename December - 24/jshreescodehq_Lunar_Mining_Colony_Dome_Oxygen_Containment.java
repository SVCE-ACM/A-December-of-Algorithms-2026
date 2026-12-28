import java.util.*;

class Main {

    static class Cell {
        int row, col, height;

        Cell(int row, int col, int height) {
            this.row = row;
            this.col = col;
            this.height = height;
        }
    }

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        int m = sc.nextInt();
        int n = sc.nextInt();

        int[][] grid = new int[m][n];
        boolean[][] visited = new boolean[m][n];

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                grid[i][j] = sc.nextInt();
            }
        }

        PriorityQueue<Cell> pq = new PriorityQueue<>(
            (a, b) -> Integer.compare(a.height, b.height)
        );

        // Four directions
        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};

        // Insert all boundary cells
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (i == 0 || i == m - 1 ||
                    j == 0 || j == n - 1) {

                    pq.offer(new Cell(i, j, grid[i][j]));
                    visited[i][j] = true;
                }
            }
        }

        int total = 0;

        // Process cells from lowest effective height
        while (!pq.isEmpty()) {

            Cell current = pq.poll();

            for (int d = 0; d < 4; d++) {

                int nr = current.row + dr[d];
                int nc = current.col + dc[d];

                if (nr >= 0 && nr < m &&
                    nc >= 0 && nc < n &&
                    !visited[nr][nc]) {

                    visited[nr][nc] = true;

                    // Calculate trapped volume
                    total += Math.max(
                        0, current.height - grid[nr][nc]
                    );

                    // Calculate updated effective height
                    int newHeight = Math.max(
                        current.height, grid[nr][nc]
                    );

                    pq.offer(new Cell(nr, nc, newHeight));
                }
            }
        }

        System.out.println(total);

        sc.close();
    }
}
