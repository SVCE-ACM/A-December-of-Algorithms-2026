
import java.util.*;

public class UniquePaths {
    static int[][] grid;
    static boolean[][] visited;
    static int rows, cols;
    static int totalCells;
    static long answer = 0;

    static int[] dr = {-1, 1, 0, 0};
    static int[] dc = {0, 0, -1, 1};

    static void dfs(int r, int c, int visitedCount) {

        if (grid[r][c] == 2) {
            if (visitedCount == totalCells) {
                answer++;
            }
            return;
        }

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];

            if (nr >= 0 && nr < rows &&
                nc >= 0 && nc < cols &&
                grid[nr][nc] != -1 &&
                !visited[nr][nc]) {

                visited[nr][nc] = true;

                dfs(nr, nc, visitedCount + 1);

                visited[nr][nc] = false;
            }
        }
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        rows = sc.nextInt();
        cols = sc.nextInt();

        grid = new int[rows][cols];
        visited = new boolean[rows][cols];

        int startRow = 0;
        int startCol = 0;
        totalCells = 0;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                grid[i][j] = sc.nextInt();

                if (grid[i][j] != -1) {
                    totalCells++;
                }

                if (grid[i][j] == 1) {
                    startRow = i;
                    startCol = j;
                }
            }
        }

        visited[startRow][startCol] = true;

        dfs(startRow, startCol, 1);

        System.out.println(answer);

        sc.close();
    }
}
