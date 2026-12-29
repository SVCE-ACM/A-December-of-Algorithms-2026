
import java.util.*;

public class CipherCrateSorting {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();

        HashMap<String, Integer> map = new HashMap<>();

        for (int i = 0; i < n; i++) {
            String word = sc.next();

            char[] chars = word.toCharArray();
            Arrays.sort(chars);

            String key = new String(chars);

            map.put(key, map.getOrDefault(key, 0) + 1);
        }

        int groupCount = map.size();
        int largestGroup = 0;

        for (int size : map.values()) {
            largestGroup = Math.max(largestGroup, size);
        }

        System.out.println(groupCount + " " + largestGroup);

        sc.close();
    }
}
