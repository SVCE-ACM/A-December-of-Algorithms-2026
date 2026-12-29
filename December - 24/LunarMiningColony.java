
import java.util.*;

public class LunarMiningColony {

    static class Cell implements Comparable<Cell> {
        int row, col, height;

        Cell(int row, int col, int height) {
            this.row = row;
            this.col = col;
            this.height = height;
        }

        public int compareTo(Cell other) {
            return Integer.compare(this.height, other.height);
        }
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int m = sc.nextInt();
        int n = sc.nextInt();

        int[][] height = new int[m][n];
        boolean[][] visited = new boolean[m][n];

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                height[i][j] = sc.nextInt();
            }
        }

        PriorityQueue<Cell> pq = new PriorityQueue<>();

        for (int i = 0; i < m; i++) {
            pq.offer(new Cell(i, 0, height[i][0]));
            visited[i][0] = true;

            if (n > 1) {
                pq.offer(new Cell(i, n - 1, height[i][n - 1]));
                visited[i][n - 1] = true;
            }
        }

        for (int j = 1; j < n - 1; j++) {
            pq.offer(new Cell(0, j, height[0][j]));
            visited[0][j] = true;

            if (m > 1) {
                pq.offer(new Cell(m - 1, j, height[m - 1][j]));
                visited[m - 1][j] = true;
            }
        }

        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};

        long water = 0;

        while (!pq.isEmpty()) {
            Cell current = pq.poll();

            for (int d = 0; d < 4; d++) {
                int nr = current.row + dr[d];
                int nc = current.col + dc[d];

                if (nr >= 0 && nr < m &&
                    nc >= 0 && nc < n &&
                    !visited[nr][nc]) {

                    visited[nr][nc] = true;

                    if (height[nr][nc] < current.height) {
                        water += current.height - height[nr][nc];
                    }

                    int newHeight = Math.max(
                        height[nr][nc],
                        current.height
                    );

                    pq.offer(new Cell(nr, nc, newHeight));
                }
            }
        }

        System.out.println(water);

        sc.close();
    }
}
