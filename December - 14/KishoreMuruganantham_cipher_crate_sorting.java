import java.util.Scanner;
import java.util.HashMap;
import java.util.Arrays;

public class KishoreMuruganantham_cipher_crate_sorting {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();

        HashMap<String, Integer> size = new HashMap<String, Integer>();

        for (int i = 0; i < n; i++) {
            String word = sc.next();
            char[] letters = word.toCharArray();
            Arrays.sort(letters);
            String key = String.valueOf(letters);

            Integer old = size.get(key);
            if (old == null) {
                size.put(key, 1);
            } else {
                size.put(key, old + 1);
            }
        }
        sc.close();

        int groups = size.size();
        int maxSize = 0;
        for (Integer v : size.values()) {
            if (v > maxSize) {
                maxSize = v;
            }
        }

        System.out.println(groups + " " + maxSize);
    }
}
