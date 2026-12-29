
import java.util.Scanner;

public class MergeTwoSortedLists {

    static class Node {
        int val;
        Node next;

        Node(int val) {
            this.val = val;
        }
    }

    static Node createList(Scanner sc, int n) {
        Node head = null;
        Node tail = null;

        for (int i = 0; i < n; i++) {
            Node newNode = new Node(sc.nextInt());

            if (head == null) {
                head = newNode;
                tail = newNode;
            } else {
                tail.next = newNode;
                tail = newNode;
            }
        }
        return head;
    }

    static Node mergeLists(Node l1, Node l2) {
        Node dummy = new Node(0);
        Node tail = dummy;

        while (l1 != null || l2 != null) {

            if (l1 != null && l1.val < 0) {
                l1 = l1.next;
            }
            else if (l2 != null && l2.val < 0) {
                l2 = l2.next;
            }
            else if (l1 == null) {
                tail.next = l2;
                break;
            }
            else if (l2 == null) {
                tail.next = l1;
                break;
            }
            else if (l1.val <= l2.val) {
                tail.next = l1;
                l1 = l1.next;
                tail = tail.next;
            }
            else {
                tail.next = l2;
                l2 = l2.next;
                tail = tail.next;
            }
        }

        return dummy.next;
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int m = sc.nextInt();

        Node list1 = createList(sc, n);
        Node list2 = createList(sc, m);

        Node result = mergeLists(list1, list2);

        if (result == null) {
            System.out.println("[]");
        } else {
            StringBuilder sb = new StringBuilder();

            while (result != null) {
                if (sb.length() > 0) {
                    sb.append(" ");
                }

                sb.append(result.val);
                result = result.next;
            }

            System.out.println(sb);
        }

        sc.close();
    }
}
