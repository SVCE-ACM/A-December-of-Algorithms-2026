#include <stdio.h>
void main() {
 int i,n,t=0,s;
 scanf("%d",&n);
 int a[n];
 for(i=0;i<n;i++){
 	scanf("%d",&s);
 	t+=s;
 	a[i]=t;
 	}
 for(i=0;i<n;i++){
 	printf("%d ", a[i]);
 }
}