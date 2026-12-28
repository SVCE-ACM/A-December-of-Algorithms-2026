
import java.util.*;

class Node {
    int data;
    Node next;

    Node(int data) {
        this.data = data;
        next = null;
    }
}

public class Main {

    public static Node merge(Node p, Node q) {

        Node dummy = new Node(0);
        Node tail = dummy;

        while (p != null && q != null) {

            if (p.data < 0) {
                p = p.next;
            }
            else if (q.data < 0) {
                q = q.next;
            }
            else if (p.data <= q.data) {
                tail.next = p;
                p = p.next;
                tail = tail.next;
            }
            else {
                tail.next = q;
                q = q.next;
                tail = tail.next;
            }
        }

        while (p != null) {
            if (p.data >= 0) {
                tail.next = p;
                tail = tail.next;
            }
            p = p.next;
        }

        while (q != null) {
            if (q.data >= 0) {
                tail.next = q;
                tail = tail.next;
            }
            q = q.next;
        }

        tail.next = null;

        return dummy.next;
    }

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int m = sc.nextInt();

        Node head1 = new Node(0);
        Node t1 = head1;

        for (int i = 0; i < n; i++) {
            Node newNode = new Node(sc.nextInt());
            t1.next = newNode;
            t1 = newNode;
        }

        Node head2 = new Node(0);
        Node t2 = head2;

        for (int i = 0; i < m; i++) {
            Node newNode = new Node(sc.nextInt());
            t2.next = newNode;
            t2 = newNode;
        }

        Node result = merge(head1.next, head2.next);

        if (result == null) {
            System.out.println("[]");
        } else {
            while (result != null) {
                System.out.print(result.data);

                if (result.next != null) {
                    System.out.print(" ");
                }

                result = result.next;
            }
        }

        sc.close();
    }
}
