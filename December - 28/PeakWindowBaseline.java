
import java.util.*;

public class PeakWindowBaseline {

    static TreeMap<Integer, Integer> low = new TreeMap<>();
    static TreeMap<Integer, Integer> high = new TreeMap<>();

    static int lowSize = 0;
    static int highSize = 0;

    static void addValue(TreeMap<Integer, Integer> map, int x) {
        map.put(x, map.getOrDefault(x, 0) + 1);
    }

    static void removeValue(TreeMap<Integer, Integer> map, int x) {
        int count = map.get(x);

        if (count == 1) {
            map.remove(x);
        } else {
            map.put(x, count - 1);
        }
    }

    static void add(int x) {
        if (low.isEmpty() || x <= low.lastKey()) {
            addValue(low, x);
            lowSize++;
        } else {
            addValue(high, x);
            highSize++;
        }

        balance();
    }

    static void remove(int x) {
        if (low.containsKey(x)) {
            removeValue(low, x);
            lowSize--;
        } else {
            removeValue(high, x);
            highSize--;
        }

        balance();
    }

    static void balance() {
        int target = (lowSize + highSize + 1) / 2;

        while (lowSize > target) {
            int x = low.lastKey();

            removeValue(low, x);
            lowSize--;

            addValue(high, x);
            highSize++;
        }

        while (lowSize < target) {
            int x = high.firstKey();

            removeValue(high, x);
            highSize--;

            addValue(low, x);
            lowSize++;
        }
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int k = sc.nextInt();

        int[] arr = new int[n];

        for (int i = 0; i < n; i++) {
            arr[i] = sc.nextInt();
        }

        int maxMedian = Integer.MIN_VALUE;
        int bestIndex = 0;

        for (int i = 0; i < n; i++) {
            add(arr[i]);

            if (i >= k) {
                remove(arr[i - k]);
            }

            if (i >= k - 1) {
                int median = low.lastKey();
                int start = i - k + 1;

                if (median > maxMedian) {
                    maxMedian = median;
                    bestIndex = start;
                }
            }
        }

        System.out.println(maxMedian + " " + bestIndex);

        sc.close();
    }
}
