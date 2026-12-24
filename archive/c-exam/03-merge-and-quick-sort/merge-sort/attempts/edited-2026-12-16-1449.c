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
    Order *tmp=malloc((size_t)(n)*sizeof(Order));
    if(tmp==NULL)return ;
    merge_sort_range(arr,tmp,0,n-1);
    free(tmp);

}

void merge_sort_range(Order *arr,Order *tmp,int left,int right){
    if(arr==NULL || tmp==NULL || left>=right)return ;
    int mid=left+(right-left)/2;
    merge_sort_range(arr,tmp,left,mid);
    merge_sort_range(arr,tmp,mid+1,right);
    merge_ranges(arr,tmp,left,mid,right);
    // free(tmp);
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
    for(int i=left;i<=right;i++){
        arr[i]=tmp[i];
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
    if(n==0)return 0;
    Order *a=malloc((size_t)n*sizeof(Order));
    if(a==NULL)return 0;
    for(int i=0;i<n;i++){
        scanf("%d %31s %d",&a[i].id,a[i].item,&a[i].price);
    }
    
    merge_sort_orders(a,n);
    print_orders(a,n);
    free(a);
    a=NULL;


    return 0;
}

/*
0->eof

1 2 add 3->2 add 3

4
3 not 3
4 all 3
5 my 3
6 people 3
->
3 not 3
4 all 3
5 my 3
6 people 3

6
6 not 2
5 do 3
-1 go 2
-4 gentle -20
8 into 30
9 that 20
->
-4 gentle -20
6 not 2
-1 go 2
5 do 3
9 that 20
8 into 30

*/