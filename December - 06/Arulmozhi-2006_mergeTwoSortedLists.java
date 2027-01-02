import java.util.*;

class ListNode {
   int val;
   ListNode next;
   ListNode(int val) {
      this.val = val;
      this.next = null;
   }
}

class Solution {
   public ListNode mergeTwoLists(ListNode list1, ListNode list2) {
      ListNode p1=list1, p2=list2, dummy=new ListNode(-1), tail=dummy;
      while(p1!=null && p1.val<0) p1=p1.next;
      while(p2!=null && p2.val<0) p2=p2.next;
      while(p1!=null && p2!=null) {
         if(p1.val<=p2.val) {
            tail.next=p1;
            p1=p1.next;
         } else {
              tail.next=p2;
              p2=p2.next;
            }
            tail=tail.next;
      }
      tail.next=(p1!=null)?p1:p2;
      return dummy.next;
   }
}

class Main {
   static ListNode createList(Scanner sc, int n) {
      ListNode dummy=new ListNode(-1), tail=dummy;
      for (int i=0;i<n;i++) {
            tail.next=new ListNode(sc.nextInt());
            tail=tail.next;
      }
      return dummy.next;
   }
   public static void main(String[] args) {
      Scanner sc=new Scanner(System.in);
      int n=sc.nextInt(), m=sc.nextInt();
      ListNode list1=createList(sc, n), list2=createList(sc, m);
      Solution obj=new Solution();
      ListNode result=obj.mergeTwoLists(list1, list2);
      if(result==null) System.out.println("[]");
      else {
         ListNode temp=result;
         while(temp!=null) {
            System.out.print(temp.val);
            if(temp.next!=null) System.out.print(" ");
            temp=temp.next;
         }
         System.out.println();
      }
        sc.close();
    }
}
