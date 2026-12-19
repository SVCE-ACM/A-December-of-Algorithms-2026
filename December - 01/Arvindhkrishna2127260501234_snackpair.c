#include<stdio.h>
int main(){
    int n;
    int arr[10];
    int target=0,c=0;
    printf("enter n");
    scanf("%d",&n);
    printf("enter target:");
    scanf("%d",&target);
    for(int i=0;i<n;i++){
        printf("enter element");
        scanf("%d",&arr[i]);
    }
    for(int i=0;i<n;i++){
        for(int j=i+2;j<n;j++){
            if(arr[i]+arr[j]==target){
                c+=1;}
            }
        }
        printf("count=%d",c);
        return 0;
    }
