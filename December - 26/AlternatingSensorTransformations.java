
import java.util.*;

public class AlternatingSensorTransformations {

    static final long MOD = 1000000007L;

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        String start = sc.next();
        String target = sc.next();

        int n = sc.nextInt();
        int len = start.length();

        String[] words = new String[n + 1];

        HashMap<String, Integer> map = new HashMap<>();

        for (int i = 0; i < n; i++) {
            words[i] = sc.next();
            map.put(words[i], i);
        }

        Integer targetId = map.get(target);

        if (targetId == null) {
            System.out.println("-1 0");
            sc.close();
            return;
        }

        int startId = map.getOrDefault(start, n);
        words[n] = start;

        int totalStates = (n + 1) * (len + 1);

        int[] dist = new int[totalStates];
        long[] ways = new long[totalStates];

        Arrays.fill(dist, -1);

        Queue<Integer> queue = new LinkedList<>();

        // Previous position = -1
        int startState = startId * (len + 1);

        dist[startState] = 0;
        ways[startState] = 1;

        queue.offer(startState);

        while (!queue.isEmpty()) {

            int state = queue.poll();

            int wordId = state / (len + 1);
            int previousPos = state % (len + 1) - 1;

            String current = words[wordId];
            int currentDist = dist[state];

            char[] chars = current.toCharArray();

            for (int pos = 0; pos < len; pos++) {

                // Cannot change the previous position
                if (pos == previousPos) {
                    continue;
                }

                char original = chars[pos];

                for (char ch = 'a'; ch <= 'z'; ch++) {

                    if (ch == original) {
                        continue;
                    }

                    chars[pos] = ch;

                    String nextWord = new String(chars);

                    Integer nextId = map.get(nextWord);

                    if (nextId != null) {

                        int nextState =
                            nextId * (len + 1) + pos + 1;

                        if (dist[nextState] == -1) {

                            dist[nextState] = currentDist + 1;
                            ways[nextState] = ways[state];

                            queue.offer(nextState);

                        } else if (dist[nextState] == currentDist + 1) {

                            ways[nextState] =
                                (ways[nextState] + ways[state]) % MOD;
                        }
                    }
                }

                chars[pos] = original;
            }
        }

        int minMoves = Integer.MAX_VALUE;
        long totalWays = 0;

        // Check all possible last changed positions
        for (int pos = 0; pos < len; pos++) {

            int targetState =
                targetId * (len + 1) + pos + 1;

            if (dist[targetState] != -1) {

                if (dist[targetState] < minMoves) {
                    minMoves = dist[targetState];
                    totalWays = ways[targetState];
                } else if (dist[targetState] == minMoves) {
                    totalWays =
                        (totalWays + ways[targetState]) % MOD;
                }
            }
        }

        if (minMoves == Integer.MAX_VALUE) {
            System.out.println("-1 0");
        } else {
            System.out.println(minMoves + " " + totalWays);
        }

        sc.close();
    }
}
