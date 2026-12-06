import java.util.ArrayDeque;
import java.util.Queue;
import java.util.Scanner;

public class KishoreMuruganantham_spore_spread {
    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);
        int m = in.nextInt();
        int n = in.nextInt();
        int[][] grid = new int[m][n];
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                grid[i][j] = in.nextInt();
            }
        }

        Queue<int[]> queue = new ArrayDeque<>();
        int fresh = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    fresh++;
                } else if (grid[i][j] == 2) {
                    queue.add(new int[]{i, j});
                }
            }
        }

        int minutes = 0;
        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};

        while (fresh > 0 && !queue.isEmpty()) {
            int size = queue.size();
            boolean infectedThisMinute = false;
            for (int s = 0; s < size; s++) {
                int[] cell = queue.remove();
                int r = cell[0];
                int c = cell[1];
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];
                    if (nr >= 0 && nr < m && nc >= 0 && nc < n && grid[nr][nc] == 1) {
                        grid[nr][nc] = 2;
                        fresh--;
                        queue.add(new int[]{nr, nc});
                        infectedThisMinute = true;
                    }
                }
            }
            if (infectedThisMinute) {
                minutes++;
            }
        }

        if (fresh > 0) {
            System.out.println(-1);
        } else {
            System.out.println(minutes);
        }
        in.close();
    }
}
