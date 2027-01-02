
import java.util.*;

class Main {

    public static int lunarMiningColony(int[][] pressureMap) {

        PriorityQueue<int[]> pq = new PriorityQueue<>(
            (a, b) -> Integer.compare(a[0], b[0])
        );

        int m = pressureMap.length;
        int n = pressureMap[0].length;
        int water = 0;

        boolean[][] visited = new boolean[m][n];

        for(int i = 0; i < m; i++) {
            for(int j = 0; j < n; j++) {
                if(i == 0 || i == m-1 || j == 0 || j == n-1) {
                    pq.offer(new int[]{pressureMap[i][j], i, j});
                    visited[i][j] = true;
                }
            }
        }

        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};

        while(!pq.isEmpty()) {
            int[] curr = pq.poll();

            int height = curr[0];
            int row = curr[1];
            int col = curr[2];

            for(int i = 0; i < 4; i++) {
                int nr = row + dr[i];
                int nc = col + dc[i];

                if(nr >= 0 && nr < m &&
                   nc >= 0 && nc < n &&
                   !visited[nr][nc]) {

                    visited[nr][nc] = true;

                    water += Math.max(0, height - pressureMap[nr][nc]);

                    pq.offer(new int[]{
                        Math.max(height, pressureMap[nr][nc]), nr, nc
                    });
                }
            }
        }

        return water;
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int m = sc.nextInt();
        int n = sc.nextInt();

        int[][] pressureMap = new int[m][n];

        for(int i = 0; i < m; i++) {
            for(int j = 0; j < n; j++) {
                pressureMap[i][j] = sc.nextInt();
            }
        }

        System.out.println(lunarMiningColony(pressureMap));

        sc.close();
    }
}
