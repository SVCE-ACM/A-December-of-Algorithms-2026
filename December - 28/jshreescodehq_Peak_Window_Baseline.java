import java.util.*;

class Main {

    static PriorityQueue<Integer> lower =
        new PriorityQueue<>(Collections.reverseOrder());

    static PriorityQueue<Integer> upper =
        new PriorityQueue<>();

    static HashMap<Integer, Integer> delayed = new HashMap<>();

    static int lowerSize = 0;
    static int upperSize = 0;

    static void prune(PriorityQueue<Integer> heap) {

        while (!heap.isEmpty()) {

            int value = heap.peek();

            if (delayed.getOrDefault(value, 0) > 0) {

                heap.poll();

                int count = delayed.get(value);

                if (count == 1) {
                    delayed.remove(value);
                } else {
                    delayed.put(value, count - 1);
                }

            } else {
                break;
            }
        }
    }

    static void balance() {

        int required = (lowerSize + upperSize + 1) / 2;

        while (lowerSize > required) {

            prune(lower);

            int value = lower.poll();
            lowerSize--;

            upper.offer(value);
            upperSize++;
        }

        while (lowerSize < required) {

            prune(upper);

            int value = upper.poll();
            upperSize--;

            lower.offer(value);
            lowerSize++;
        }

        prune(lower);
        prune(upper);
    }

    static void add(int value) {

        prune(lower);

        if (lower.isEmpty() || value <= lower.peek()) {
            lower.offer(value);
            lowerSize++;
        } else {
            upper.offer(value);
            upperSize++;
        }

        balance();
    }

    static void remove(int value) {

        prune(lower);

        delayed.put(value,
            delayed.getOrDefault(value, 0) + 1);

        if (!lower.isEmpty() && value <= lower.peek()) {
            lowerSize--;

            if (!lower.isEmpty() && lower.peek() == value) {
                prune(lower);
            }

        } else {
            upperSize--;

            if (!upper.isEmpty() && upper.peek() == value) {
                prune(upper);
            }
        }

        balance();
    }

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int k = sc.nextInt();

        int[] arr = new int[n];

        for (int i = 0; i < n; i++) {
            arr[i] = sc.nextInt();
        }

        for (int i = 0; i < k; i++) {
            add(arr[i]);
        }

        int maxMedian = lower.peek();
        int bestIndex = 0;

        for (int i = k; i < n; i++) {

            remove(arr[i - k]);
            add(arr[i]);

            int median = lower.peek();

            if (median > maxMedian) {
                maxMedian = median;
                bestIndex = i - k + 1;
            }
        }

        System.out.println(maxMedian + " " + bestIndex);

        sc.close();
    }
}
