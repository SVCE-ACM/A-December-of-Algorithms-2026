import java.util.*;

class Main {

    public static int[] theSmartCampusResourceTracker(int[] registrations) {
        int[] result = new int[registrations.length];

        result[0] = registrations[0];

        for (int i = 1; i < registrations.length; i++) {
            result[i] = result[i - 1] + registrations[i];
        }

        return result;
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();

        int[] registrations = new int[n];

        for (int i = 0; i < n; i++) {
            registrations[i] = sc.nextInt();
        }

        int[] result = theSmartCampusResourceTracker(registrations);

        for (int i = 0; i < n; i++) {
            System.out.print(result[i] + (i == n - 1 ? "" : " "));
        }

        sc.close();
    }
}