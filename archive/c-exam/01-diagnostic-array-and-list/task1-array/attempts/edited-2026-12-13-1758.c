#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Equipment {
    int id,power;
    char model[32];
} Equipment;

// void swap_equipment(Equipment *a, Equipment *b);
void selection_sort_equipment(Equipment *arr, int n);
int deduplicate_keep_max(Equipment *arr, int n);
void print_equipment(const Equipment *arr, int n);

void print_equipment(const Equipment *arr,int n){
    for(int i=0;i<n;i++){
        printf("%d %s %d\n",arr[i].id,arr[i].model,arr[i].power);
    }
}

void swap_equipment(Equipment *a,Equipment *b){
    Equipment tmp=*a;
    *a=*b;
    *b=tmp;
}

int deduplicate_keep_max(Equipment *arr,int n){
    Equipment *r=arr+1,*w=arr+1;
    int cnt=0;
    if(n==1)return 1;
    for(int i=1;i<n;i++){
        r++;
        if(r==arr+n-1 || strcmp(r->model,(r+1)->model)!=0){
           *w=*r;
           w++;
           cnt++; 
        }
    }
    return cnt;
}

void selection_sort_equipment(Equipment *arr,int n){
    for(int i=0;i<n-1;i++){
        int flag=i;
        for(int j=i+1;j<n;j++){
            int tmp=strcmp(arr[j].model,arr[flag].model);
            if(tmp==0){
                if(arr[j].power==arr[flag].power){
                    if(arr[j].id<arr[flag].id){
                        flag=j;
                    }
                }else {
                        if(arr[j].power<arr[flag].power)flag=j;
                    }
            }else {
                tmp>0?(flag=j):1;
            }
        }
        swap_equipment(arr+i,arr+flag);
    }
}

int main(){
    int n,i;
    scanf("%d",&n);
    if(n<=0){
        printf("SORTED:\nDEDUP_COUNT: \n");
    }
    Equipment list[100];
    for(i=0;i<n;i++){
        scanf("%d %31s %d",&list[i].id,list[i].model,&list[i].power);
    }
    selection_sort_equipment(list,n);
    printf("SORTED:\n");
    print_equipment(list,n);
    int ans=deduplicate_keep_max(list,n);
    printf("DEDUP_COUNT: %d\n",ans);
    print_equipment(list,ans);


    return 0;
}