import java.util.*;

class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();

        HashMap<String, Integer> map = new HashMap<>();

        for (int i = 0; i < n; i++) {

            String word = sc.next();

            char[] arr = word.toCharArray();
            Arrays.sort(arr);

            String key = new String(arr);

            if (map.containsKey(key)) {
                map.put(key, map.get(key) + 1);
            }
            else {
                map.put(key, 1);
            }
        }

        int groups = map.size();
        int maxSize = 0;

        for (int size : map.values()) {
            if (size > maxSize) {
                maxSize = size;
            }
        }

        System.out.println(groups + " " + maxSize);
    }
}
