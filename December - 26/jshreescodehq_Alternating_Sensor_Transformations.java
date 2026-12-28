import java.util.*;

class Main {

    static final int MOD = 1_000_000_007;

    static class State {
        String word;
        int lastPos;
        int dist;

        State(String word, int lastPos, int dist) {
            this.word = word;
            this.lastPos = lastPos;
            this.dist = dist;
        }
    }

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        String start = sc.next();
        String target = sc.next();

        int n = sc.nextInt();
        int L = start.length();

        HashSet<String> dict = new HashSet<>();

        for (int i = 0; i < n; i++) {
            dict.add(sc.next());
        }

        if (!dict.contains(target)) {
            System.out.println("-1 0");
            return;
        }

        // State: word + previous changed position
        HashMap<String, Integer> dist = new HashMap<>();
        HashMap<String, Long> ways = new HashMap<>();

        Queue<State> queue = new LinkedList<>();

        // -1 means no previous position
        String initial = start + "#-1";

        dist.put(initial, 0);
        ways.put(initial, 1L);

        queue.offer(new State(start, -1, 0));

        int minMoves = -1;
        long totalWays = 0;

        while (!queue.isEmpty()) {

            State current = queue.poll();

            String word = current.word;
            int lastPos = current.lastPos;
            int steps = current.dist;

            String currentKey = word + "#" + lastPos;

            long currentWays = ways.get(currentKey);

            if (minMoves != -1 && steps >= minMoves) {
                continue;
            }

            if (word.equals(target)) {
                minMoves = steps;
                totalWays = (totalWays + currentWays) % MOD;
                continue;
            }

            char[] arr = word.toCharArray();

            for (int i = 0; i < L; i++) {

                // Cannot change the same position consecutively
                if (i == lastPos) {
                    continue;
                }

                char original = arr[i];

                for (char ch = 'a'; ch <= 'z'; ch++) {

                    if (ch == original) {
                        continue;
                    }

                    arr[i] = ch;

                    String nextWord = new String(arr);

                    if (dict.contains(nextWord)) {

                        String nextKey = nextWord + "#" + i;

                        int nextDist = steps + 1;

                        if (!dist.containsKey(nextKey)) {

                            dist.put(nextKey, nextDist);
                            ways.put(nextKey, currentWays);

                            queue.offer(
                                new State(nextWord, i, nextDist)
                            );

                        } else if (dist.get(nextKey) == nextDist) {

                            ways.put(
                                nextKey,
                                (ways.get(nextKey) + currentWays) % MOD
                            );
                        }
                    }
                }

                arr[i] = original;
            }
        }

        if (minMoves == -1) {
            System.out.println("-1 0");
        } else {
            System.out.println(minMoves + " " + totalWays);
        }

        sc.close();
    }
}
