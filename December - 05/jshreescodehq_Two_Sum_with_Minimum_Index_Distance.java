import java.util.*;
public class Main {
    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int target = sc.nextInt();
        int d = sc.nextInt();

        int[] a = new int[n];

        for (int i = 0; i < n; i++) {
            a[i] = sc.nextInt();
        }

        HashMap<Integer, Integer> map = new HashMap<>();

        for (int j = d; j < n; j++) {

            int index = j - d;

            if (!map.containsKey(a[index])) {
                map.put(a[index], index);
            }

            int required = target - a[j];

            if (map.containsKey(required)) {
                System.out.println(map.get(required) + " " + j);
                sc.close();
                return;
            }
        }

        System.out.println("-1 -1");

        sc.close();
    }
}
