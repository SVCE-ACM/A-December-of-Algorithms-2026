import java.util.*;

class Solution {
    public int sporeSpread(int[][] grid) {
        Queue<int[]> q=new LinkedList<>();
        int fresh=0, minutes=0, m=grid.length, n=grid[0].length;
        for(int i=0;i<m;i++) {
            for(int j=0;j<n;j++) {
                if(grid[i][j]==2) q.add(new int[]{i, j});
                if(grid[i][j]==1) fresh++;
            }
        }
        if(fresh==0) return 0;
        while(!q.isEmpty()) {
            int size=q.size();
            boolean rotten=false;
            for(int k=0;k<size;k++) {
                int[] pos=q.poll();
                int i=pos[0], j=pos[1];
                if(j-1>=0 && grid[i][j-1]==1) {
                    grid[i][j-1]=2;
                    q.add(new int[]{i, j - 1});
                    fresh--;
                    rotten=true;
                }
                if(j+1<n && grid[i][j+1]==1) {
                    grid[i][j+1]=2;
                    q.add(new int[]{i, j + 1});
                    fresh--;
                    rotten=true;
                }
                if(i-1>=0 && grid[i-1][j]==1) {
                    grid[i-1][j]=2;
                    q.add(new int[]{i - 1, j});
                    fresh--;
                    rotten=true;
                }
                if(i+1<m && grid[i+1][j]==1) {
                    grid[i+1][j]=2;
                    q.add(new int[]{i + 1, j});
                    fresh--;
                    rotten=true;
                }
            }
            if(rotten) minutes++;
        }
        if(fresh>0) return -1;
        return minutes;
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

        Solution obj = new Solution();

        System.out.println(obj.sporeSpread(grid));

        sc.close();
    }
}
