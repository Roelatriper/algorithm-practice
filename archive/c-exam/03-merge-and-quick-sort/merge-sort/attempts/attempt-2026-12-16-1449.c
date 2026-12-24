#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;          /* unique positive integer order ID */
    char item[32];   /* single-word item name, no spaces, max 31 chars */
    int price;       /* non-negative integer price */
} Order;

void merge_ranges(Order *arr, Order *tmp, int left, int mid, int right);
void merge_sort_range(Order *arr, Order *tmp, int left, int right);
void merge_sort_orders(Order *arr, int n);
void print_orders(const Order *arr, int n);

void merge_sort_orders(Order *arr,int n){
    if(arr==NULL || n<=1)return ;
    Order *tmp=malloc(sizeof(Order [n]));
    if(tmp==NULL)return ;
    merge_sort_range(arr,tmp,0,n-1);

}

void merge_sort_range(Order *arr,Order *tmp,int left,int right){
    if(arr==NULL || tmp==NULL || left>=right)return ;
    int mid=left+(right-left)/2;
    merge_ranges(arr,tmp,0,(0+left)/2,left);
    merge_ranges(arr,tmp,mid+1,(mid+(right-mid)/2),right);
    merge_ranges(arr,tmp,left,mid,right);
    for(int i=0;i<right;i++){
        tmp[i]=arr[i];
    }
}

void merge_ranges(Order *arr,Order *tmp,int left,int mid,int right){
    int i=left,j=mid+1,k=left;
    while(i<=mid && j<=right){
        if(arr[i].price<=arr[j].price){
            tmp[k].id=arr[i].id;
            strcpy(tmp[k].item,arr[i].item);
            tmp[k++].price=arr[i++].price;
        }else {
            tmp[k].id=arr[j].id;
            strcpy(tmp[k].item,arr[j].item);
            tmp[k++].price=arr[j++].price;
        }
    }
    while(i<=mid){
        tmp[k].id=arr[i].id;
        strcpy(tmp[k].item,arr[i].item);
        tmp[k++].price=arr[i++].price;
    }
    while(j<=right){
        tmp[k].id=arr[j].id;
        strcpy(tmp[k].item,arr[j].item);
        tmp[k++].price=arr[j++].price;
    }
    return ;
}

void print_orders(const Order *arr,int n){
    for(int i=0;i<n;i++){
        printf("%d %s %d\n",arr[i].id,arr[i].item,arr[i].price);
    }
    return ;
}

int main(void){
    int n;
    scanf("%d",&n);
    Order *a=malloc(sizeof(Order[n]));
    for(int i=0;i<n;i++){
        scanf("%d %31s %d",&a[i].id,a[i].item,&a[i].price);
    }
    
    merge_sort_orders(a,n);
    print_orders(a,n);
    free(a);
    a=NULL;


    return 0;
}