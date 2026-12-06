import java.util.Scanner;

public class KishoreMuruganantham_merge_sorted_lists_no_negatives {

    static class ListNode {
        int val;
        ListNode next;
        ListNode(int val) {
            this.val = val;
        }
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        int m = sc.nextInt();

        ListNode head1 = null, tail1 = null;
        for (int i = 0; i < n; i++) {
            ListNode node = new ListNode(sc.nextInt());
            if (head1 == null) {
                head1 = node;
                tail1 = node;
            } else {
                tail1.next = node;
                tail1 = node;
            }
        }

        ListNode head2 = null, tail2 = null;
        for (int i = 0; i < m; i++) {
            ListNode node = new ListNode(sc.nextInt());
            if (head2 == null) {
                head2 = node;
                tail2 = node;
            } else {
                tail2.next = node;
                tail2 = node;
            }
        }

        ListNode dummy = new ListNode(0);
        ListNode tail = dummy;
        ListNode p = head1, q = head2;
        while (p != null && q != null) {
            if (p.val <= q.val) {
                if (p.val >= 0) {
                    tail.next = p;
                    tail = p;
                }
                p = p.next;
            } else {
                if (q.val >= 0) {
                    tail.next = q;
                    tail = q;
                }
                q = q.next;
            }
        }
        while (p != null) {
            if (p.val >= 0) {
                tail.next = p;
                tail = p;
            }
            p = p.next;
        }
        while (q != null) {
            if (q.val >= 0) {
                tail.next = q;
                tail = q;
            }
            q = q.next;
        }
        tail.next = null;

        ListNode cur = dummy.next;
        if (cur == null) {
            System.out.println("[]");
        } else {
            StringBuilder sb = new StringBuilder();
            while (cur != null) {
                if (sb.length() > 0) {
                    sb.append(' ');
                }
                sb.append(cur.val);
                cur = cur.next;
            }
            System.out.println(sb.toString());
        }
        sc.close();
    }
}
