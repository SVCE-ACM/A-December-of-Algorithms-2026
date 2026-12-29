
import java.util.Scanner;

public class CraterFields {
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
        int largestArea = 0;

        int[] stack = new int[m * n];

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (grid[i][j] == 1) {
                    fields++;

                    int top = 0;
                    int area = 0;

                    stack[top] = i * n + j;
                    grid[i][j] = 0;

                    while (top >= 0) {
                        int current = stack[top--];
                        area++;

                        int row = current / n;
                        int col = current % n;

                        // Up
                        if (row > 0 && grid[row - 1][col] == 1) {
                            grid[row - 1][col] = 0;
                            stack[++top] = (row - 1) * n + col;
                        }

                        // Down
                        if (row < m - 1 && grid[row + 1][col] == 1) {
                            grid[row + 1][col] = 0;
                            stack[++top] = (row + 1) * n + col;
                        }

                        // Left
                        if (col > 0 && grid[row][col - 1] == 1) {
                            grid[row][col - 1] = 0;
                            stack[++top] = row * n + col - 1;
                        }

                        // Right
                        if (col < n - 1 && grid[row][col + 1] == 1) {
                            grid[row][col + 1] = 0;
                            stack[++top] = row * n + col + 1;
                        }
                    }

                    largestArea = Math.max(largestArea, area);
                }
            }
        }

        System.out.println(fields + " " + largestArea);

        sc.close();
    }
}
