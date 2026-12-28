import java.util.*;

class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int m = sc.nextInt();
        int n = sc.nextInt();

        int[][] grid = new int[m][n];

        Queue<int[]> q = new LinkedList<>();

        int healthyCount = 0;

        // Read grid and find initially infected and healthy plants
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                grid[i][j] = sc.nextInt();

                if (grid[i][j] == 2) {
                    q.add(new int[]{i, j});
                } else if (grid[i][j] == 1) {
                    healthyCount++;
                }
            }
        }

        int[] row = {-1, 1, 0, 0};
        int[] col = {0, 0, -1, 1};

        int minutes = 0;

        // Multi-Source BFS
        while (!q.isEmpty() && healthyCount > 0) {

            int size = q.size();
            boolean spread = false;

            // Process one complete level
            for (int i = 0; i < size; i++) {

                int[] current = q.poll();

                int r = current[0];
                int c = current[1];

                // Check four directions
                for (int k = 0; k < 4; k++) {

                    int nr = r + row[k];
                    int nc = c + col[k];

                    if (nr >= 0 && nr < m &&
                        nc >= 0 && nc < n &&
                        grid[nr][nc] == 1) {

                        grid[nr][nc] = 2;

                        q.add(new int[]{nr, nc});

                        healthyCount--;
                        spread = true;
                    }
                }
            }

            if (spread) {
                minutes++;
            }
        }

        if (healthyCount > 0) {
            System.out.println(-1);
        } else {
            System.out.println(minutes);
        }

        sc.close();
    }
}
