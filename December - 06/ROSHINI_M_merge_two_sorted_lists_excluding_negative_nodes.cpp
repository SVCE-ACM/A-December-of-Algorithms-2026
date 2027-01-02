#include<iostream>
using namespace std;

struct List{
	int val;
	List *next;
};

struct List* mergeTwoSortedList(List *head1, List *head2)
{
	struct List *head=nullptr,*p=nullptr;
	struct List *l1 = head1, *l2 = head2;
	//Comparing 2 values
	while( l1 && l2)
	{
		
		// Excluding negative nodes
		if(l1->val < 0)
		{
		
				l1=l1->next;
			continue;
		}
		if(l2->val < 0)
		{
			
			l2=l2->next;
			continue;
		}
		
		//Initializing head
		if(!head)
		{
			if(l1->val<l2->val)
			{
				head = l1;
				l1=l1->next;
			}
			else
			{
				head = l2;
				l2=l2->next;
			}
		p = head;
		continue;
		}
		
		
		if(l1->val < l2->val)
		{
			p->next = l1;
			p = p->next;
			l1 = l1->next;
			
		}
		else{
			p->next = l2;
			p = p->next;
			l2 = l2->next;
		}
	}
	
	while( l1 )
	{
		if(l1->val < 0)
		{
			
			l1 = l1->next;
			continue;
		}
		 
		if(!head)
		{
			head = l1;
			p = head;
			l1 = l1->next;
		}
		else{
			p->next = l1;
			p = p->next;
			l1 = l1->next;
		}
	}
	
	while( l2 )
	{
		if(l2->val < 0)
		{
			l2 = l2->next;
			continue;
		}
		
		if(!head)
		{
			head = l2;
			p = head;
			l2 = l2->next;
		}
		else
		{
			p->next = l2;
			l2 = l2->next;
			p = p->next;
		}
	}
	if(p)
		p->next = nullptr;
	return head;
}

void display(struct List *nums)
{
	if(nums==nullptr)
		{
			cout<<"[]";
			return;
		}	
	struct List *temp = nums;
	while(temp!=nullptr)
		{
			cout<<temp->val<<" ";
			temp = temp->next;
		}
}

int main(){
	int n1,n2;
	List *l1=nullptr,*l2=nullptr,*head1=nullptr,*head2=nullptr;
	cin>>n1>>n2;
	for(int i = 0 ; i<n1 ; i++)
	{
		List *newNode = new List;
		cin>>newNode->val;
		newNode->next = nullptr;
		if(head1==nullptr)
			{
				head1=newNode;
				l1 = newNode;
			}
			
		else
		{
			l1->next = newNode;
			l1 = l1->next;
		}		
		
	}
	for(int i = 0 ; i<n2 ; i++)
	{
		List *newNode = new List;
		cin>>newNode->val;
		newNode->next = nullptr;		
		if(head2 == nullptr)
			{
				head2 = newNode;
				l2 = newNode;
			}
		else
		{
			l2->next = newNode;
			l2 = l2->next;
			}	
	}
	List *ans = mergeTwoSortedList(head1,head2);
	display(ans);
}