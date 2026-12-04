import java.util.Scanner;

public class KishoreMuruganantham_trionic_array {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        int[] a = new int[n];
        for (int i = 0; i < n; i++) {
            a[i] = sc.nextInt();
        }

        int phase = 0;
        boolean valid = true;
        for (int i = 1; i < n; i++) {
            if (a[i] == a[i - 1]) {
                valid = false;
                break;
            }
            if (phase == 0) {
                if (a[i] > a[i - 1]) {
                } else {
                    phase = 1;
                }
            } else if (phase == 1) {
                if (a[i] < a[i - 1]) {
                } else {
                    phase = 2;
                }
            } else {
                if (a[i] < a[i - 1]) {
                    valid = false;
                    break;
                }
            }
        }

        if (phase < 2) {
            valid = false;
        }
        System.out.println(valid);
        sc.close();
    }
}
