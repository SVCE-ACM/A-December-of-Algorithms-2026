import java.util.*;

class Solution {
   public int DFS(int[][] grid, int row, int col, int m, int n) {
        Stack<int[]> stack = new Stack<>();
        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};
        int area = 0;
        stack.push(new int[]{row, col});
        grid[row][col] = 0;
        while (!stack.isEmpty()) {
            int[] current = stack.pop();
            int r = current[0];
            int c = current[1];
            area++;
            for (int k = 0; k < 4; k++) {
                int newRow = r + dr[k];
                int newCol = c + dc[k];
                if (newRow >= 0 && newRow < m &&
                    newCol >= 0 && newCol < n &&
                    grid[newRow][newCol] == 1) {
                    grid[newRow][newCol] = 0;
                    stack.push(new int[]{newRow, newCol});
                }
            }
        }
        return area;
    }

    public int[] craterFields(int[][] grid, int m, int n) {

        int count = 0;
        int maxArea = 0;

        for (int i = 0; i < m; i++) {

            for (int j = 0; j < n; j++) {

                if (grid[i][j] == 1) {

                    count++;

                    int area = DFS(grid, i, j, m, n);

                    maxArea = Math.max(maxArea, area);
                }
            }
        }

        return new int[]{count, maxArea};
    }
}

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

        Solution sol = new Solution();

        int[] result = sol.craterFields(grid, m, n);

        System.out.println(result[0] + " " + result[1]);

        sc.close();
    }
}
