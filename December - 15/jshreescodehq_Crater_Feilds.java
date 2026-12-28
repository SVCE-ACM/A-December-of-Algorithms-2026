import java.util.*;

class Main {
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

        int fields = 0;
        int maxArea = 0;

        int[] row = {-1, 1, 0, 0};
        int[] col = {0, 0, -1, 1};

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (grid[i][j] == 1) {
                    fields++;

                    Queue<int[]> q = new LinkedList<>();
                    q.add(new int[]{i, j});

                    grid[i][j] = 0;
                    int area = 0;

                    while (!q.isEmpty()) {
                        int[] current = q.poll();

                        int r = current[0];
                        int c = current[1];

                        area++;

                        for (int k = 0; k < 4; k++) {
                            int nr = r + row[k];
                            int nc = c + col[k];

                            if (nr >= 0 && nr < m &&
                                nc >= 0 && nc < n &&
                                grid[nr][nc] == 1) {

                                q.add(new int[]{nr, nc});
                                grid[nr][nc] = 0;
                            }
                        }
                    }

                    if (area > maxArea) {
                        maxArea = area;
                    }
                }
            }
        }

        System.out.println(fields + " " + maxArea);
    }
}
