import java.util.Scanner;

public class KishoreMuruganantham_unique_paths {
    static int rows;
    static int cols;
    static int[][] grid;
    static boolean[][] visited;
    static int emptyCells;
    static int pathCount;

    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);
        rows = in.nextInt();
        cols = in.nextInt();
        grid = new int[rows][cols];
        visited = new boolean[rows][cols];
        int startR = 0;
        int startC = 0;
        emptyCells = 0;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                grid[i][j] = in.nextInt();
                if (grid[i][j] != -1) {
                    emptyCells++;
                }
                if (grid[i][j] == 1) {
                    startR = i;
                    startC = j;
                }
            }
        }

        pathCount = 0;
        visited[startR][startC] = true;
        dfs(startR, startC, 1);
        System.out.println(pathCount);
        in.close();
    }

    static void dfs(int r, int c, int walked) {
        if (grid[r][c] == 2) {
            if (walked == emptyCells) {
                pathCount++;
            }
            return;
        }
        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                    && !visited[nr][nc] && grid[nr][nc] != -1) {
                visited[nr][nc] = true;
                dfs(nr, nc, walked + 1);
                visited[nr][nc] = false;
            }
        }
    }
}
