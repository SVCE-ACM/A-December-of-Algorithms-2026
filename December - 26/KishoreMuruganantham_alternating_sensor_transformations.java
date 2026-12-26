import java.util.*;

public class KishoreMuruganantham_alternating_sensor_transformations {
    static final long MOD = 1000000007L;

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        String start = sc.next();
        String target = sc.next();
        int n = sc.nextInt();

        List<String> words = new ArrayList<>();
        Map<String, Integer> index = new HashMap<>();
        for (int i = 0; i < n; i++) {
            String w = sc.next();
            if (!index.containsKey(w)) {
                index.put(w, words.size());
                words.add(w);
            }
        }
        if (!index.containsKey(target)) {
            System.out.println("-1 0");
            return;
        }
        if (!index.containsKey(start)) {
            index.put(start, words.size());
            words.add(start);
        }

        int num = words.size();
        int L = start.length();

        int P = L + 1;
        int[][] dist = new int[num][P];
        long[][] cnt = new long[num][P];
        for (int[] row : dist) {
            Arrays.fill(row, -1);
        }

        ArrayDeque<int[]> queue = new ArrayDeque<>();
        int sIdx = index.get(start);
        int tIdx = index.get(target);
        dist[sIdx][0] = 0;
        cnt[sIdx][0] = 1;
        queue.add(new int[]{sIdx, 0});

        while (!queue.isEmpty()) {
            int[] cur = queue.poll();
            int w = cur[0];
            int p = cur[1];
            String word = words.get(w);
            int d = dist[w][p];
            long c = cnt[w][p];

            for (int q = 0; q < L; q++) {
                if (q + 1 == p) continue;
                char original = word.charAt(q);
                for (char ch = 'a'; ch <= 'z'; ch++) {
                    if (ch == original) continue;
                    String next = word.substring(0, q) + ch + word.substring(q + 1);
                    Integer nb = index.get(next);
                    if (nb == null) continue;
                    if (dist[nb][q + 1] == -1) {
                        dist[nb][q + 1] = d + 1;
                        cnt[nb][q + 1] = c;
                        queue.add(new int[]{nb, q + 1});
                    } else if (dist[nb][q + 1] == d + 1) {
                        cnt[nb][q + 1] = (cnt[nb][q + 1] + c) % MOD;
                    }
                }
            }
        }

        long best = Long.MAX_VALUE;
        for (int p = 0; p < P; p++) {
            if (dist[tIdx][p] != -1 && dist[tIdx][p] < best) {
                best = dist[tIdx][p];
            }
        }
        if (best == Long.MAX_VALUE) {
            System.out.println("-1 0");
            return;
        }
        long total = 0;
        for (int p = 0; p < P; p++) {
            if (dist[tIdx][p] == best) {
                total = (total + cnt[tIdx][p]) % MOD;
            }
        }
        System.out.println(best + " " + total);
    }
}
