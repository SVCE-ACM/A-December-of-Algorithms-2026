import java.util.Scanner;

public class KishoreMuruganantham_telemetry_climb {
    public static void main(String[] args) {
        final long MOD = 1000000007L;
        Scanner in = new Scanner(System.in);
        int n = in.nextInt();
        long[] a = new long[n];
        for (int i = 0; i < n; i++) {
            a[i] = in.nextLong();
        }

        int[] len = new int[n];
        long[] cnt = new long[n];
        int maxLen = 0;
        for (int i = 0; i < n; i++) {
            len[i] = 1;
            cnt[i] = 1;
            for (int j = 0; j < i; j++) {
                if (a[j] < a[i]) {
                    if (len[j] + 1 > len[i]) {
                        len[i] = len[j] + 1;
                        cnt[i] = cnt[j];
                    } else if (len[j] + 1 == len[i]) {
                        cnt[i] = (cnt[i] + cnt[j]) % MOD;
                    }
                }
            }
            if (len[i] > maxLen) {
                maxLen = len[i];
            }
        }

        long total = 0;
        for (int i = 0; i < n; i++) {
            if (len[i] == maxLen) {
                total = (total + cnt[i]) % MOD;
            }
        }

        System.out.println(maxLen + " " + total);
        in.close();
    }
}
