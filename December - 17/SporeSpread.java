
import java.util.*;

public class SporeSpread {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int m = sc.nextInt();
        int n = sc.nextInt();

        int[][] grid = new int[m][n];
        Queue<int[]> queue = new LinkedList<>();

        int healthy = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                grid[i][j] = sc.nextInt();

                if (grid[i][j] == 2) {
                    queue.offer(new int[]{i, j});
                } else if (grid[i][j] == 1) {
                    healthy++;
                }
            }
        }

        int[][] directions = {
            {-1, 0},
            {1, 0},
            {0, -1},
            {0, 1}
        };

        int minutes = 0;

        while (!queue.isEmpty() && healthy > 0) {
            int size = queue.size();
            boolean infectedThisMinute = false;

            for (int i = 0; i < size; i++) {
                int[] current = queue.poll();

                int row = current[0];
                int col = current[1];

                for (int[] dir : directions) {
                    int nr = row + dir[0];
                    int nc = col + dir[1];

                    if (nr >= 0 && nr < m &&
                        nc >= 0 && nc < n &&
                        grid[nr][nc] == 1) {

                        grid[nr][nc] = 2;
                        healthy--;

                        queue.offer(new int[]{nr, nc});
                        infectedThisMinute = true;
                    }
                }
            }

            if (infectedThisMinute) {
                minutes++;
            }
        }

        System.out.println(healthy == 0 ? minutes : -1);

        sc.close();
    }
}
