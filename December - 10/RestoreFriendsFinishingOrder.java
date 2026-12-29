
import java.util.Scanner;
import java.util.HashSet;

public class RestoreFriendsFinishingOrder {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int m = sc.nextInt();

        int[] order = new int[n];

        for (int i = 0; i < n; i++) {
            order[i] = sc.nextInt();
        }

        HashSet<Integer> friends = new HashSet<>();

        for (int i = 0; i < m; i++) {
            friends.add(sc.nextInt());
        }

        StringBuilder result = new StringBuilder();

        for (int i = 0; i < n; i++) {
            if (friends.contains(order[i])) {
                if (result.length() > 0) {
                    result.append(" ");
                }
                result.append(order[i]);
            }
        }

        System.out.println(result);

        sc.close();
    }
}
