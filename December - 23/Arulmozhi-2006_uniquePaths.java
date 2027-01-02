
import java.util.*;

class Main {

    public static int uniquePaths(int[][] grid) {
        int count = 0;
        int startRow = 0, startCol = 0;

        int[][] visited = new int[grid.length][grid[0].length];

        for(int i = 0; i < grid.length; i++) {
            for(int j = 0; j < grid[0].length; j++) {
                if(grid[i][j] != -1) {
                    count++;
                }

                if(grid[i][j] == 1) {
                    startRow = i;
                    startCol = j;
                }
            }
        }

        return dfs(grid, startRow, startCol, count, visited);
    }

    public static int dfs(int[][] grid, int row, int col,
                          int remaining, int[][] visited) {

        if(grid[row][col] == 2) {
            return remaining == 1 ? 1 : 0;
        }

        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};

        visited[row][col] = 1;
        remaining--;

        int paths = 0;

        for(int i = 0; i < 4; i++) {
            int nr = row + dr[i];
            int nc = col + dc[i];

            if(nr >= 0 && nr < grid.length &&
               nc >= 0 && nc < grid[0].length &&
               grid[nr][nc] != -1 &&
               visited[nr][nc] == 0) {

                paths += dfs(grid, nr, nc, remaining, visited);
            }
        }

        visited[row][col] = 0;

        return paths;
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int m = sc.nextInt();
        int n = sc.nextInt();

        int[][] grid = new int[m][n];

        for(int i = 0; i < m; i++) {
            for(int j = 0; j < n; j++) {
                grid[i][j] = sc.nextInt();
            }
        }

        System.out.println(uniquePaths(grid));

        sc.close();
    }
}
