#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

struct ListNode{
    int data;
    ListNode* next;

    //single node creation
    ListNode(int value){
        data = value;
        next = nullptr;
    }

};

class Solution{
    public:

    ListNode* createList(vector<int> arr){
        if(arr.empty()){
            return nullptr;
        }
        ListNode* head = new ListNode(arr[0]);
        ListNode* current = head;
        for(int i=1;i<arr.size();i++){
            current->next = new ListNode(arr[i]);
            current = current->next;
        }
        return head;
    }

    void printList(ListNode* head){
        while(head!=nullptr){
            cout<<head->data<<" ";
            head = head->next;
        }
        cout<<endl;
    }

    ListNode* mergeList(ListNode* list1,ListNode* list2){
        vector<int> values;
        ListNode* curr = list1;

        while(curr!=nullptr){
            if(curr->data >=0){
                values.push_back(curr->data);
                curr=curr->next;
                continue;
            }
            curr = curr->next;
        }

        curr = list2;
        while(curr!=nullptr){
            if(curr->data >=0){
                values.push_back(curr->data);
                curr=curr->next;
                continue;
            }
            curr = curr->next;
        }

        sort(values.begin(),values.end());
        ListNode* dummy = new ListNode(0);
        ListNode* tail = dummy;
        for(int value:values){
            tail->next = new ListNode(value);
            tail=tail->next;
        }
        return dummy->next;
    }
};

int main(){
    int n,m;
    cin>>n;
    cin>>m;
    
    vector<int> list1(n);
    vector<int> list2(m);

    for(int i=0;i<n;i++){
        cin>>list1[i];
    }

    for(int i=0;i<m;i++){
        cin>>list2[i];
    }

    Solution s;
    ListNode* Linkedlist1 = s.createList(list1);
    ListNode* Linkedlist2 = s.createList(list2);

    ListNode* mergedList = s.mergeList(Linkedlist1,Linkedlist2);

    s.printList(mergedList);

    return 0;
}