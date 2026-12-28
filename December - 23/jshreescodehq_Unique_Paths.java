import java.util.*;

class Main {

    static int m, n;
    static int[] dr = {-1, 1, 0, 0};
    static int[] dc = {0, 0, -1, 1};

    static int dfs(int[][] grid, int r, int c, int remaining) {

        // Reached destination
        if (grid[r][c] == 2) {
            return remaining == 1 ? 1 : 0;
        }

        // Save original value
        int temp = grid[r][c];

        // Mark current cell as visited
        grid[r][c] = -1;

        int count = 0;

        // Explore all four directions
        for (int d = 0; d < 4; d++) {

            int nr = r + dr[d];
            int nc = c + dc[d];

            // Check boundaries and obstacles
            if (nr >= 0 && nr < m &&
                nc >= 0 && nc < n &&
                grid[nr][nc] != -1) {

                count += dfs(grid, nr, nc, remaining - 1);
            }
        }

        // Backtrack: restore original value
        grid[r][c] = temp;

        return count;
    }

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        m = sc.nextInt();
        n = sc.nextInt();

        int[][] grid = new int[m][n];

        int startRow = 0;
        int startCol = 0;
        int total = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                grid[i][j] = sc.nextInt();

                if (grid[i][j] != -1) {
                    total++;
                }

                if (grid[i][j] == 1) {
                    startRow = i;
                    startCol = j;
                }
            }
        }

        int answer = dfs(grid, startRow, startCol, total);

        System.out.println(answer);

        sc.close();
    }
}
