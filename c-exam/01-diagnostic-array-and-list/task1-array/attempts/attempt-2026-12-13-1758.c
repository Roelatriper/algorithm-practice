#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Equipment {
    int id,power,is_selected;
    char name[32];
} Equipment;

void swap_equipment(Equipment *a, Equipment *b);
void selection_sort_equipment(Equipment *arr, int n);
int deduplicate_keep_max(Equipment *arr, int n);
void print_equipment(const Equipment *arr, int n);

void print_equipment(const Equipment *arr,int n){
    for(int i=0;i<n;i++){
        if(arr[i].is_selected==0){
            printf("%d %s %d\n",arr[i].id,arr[i].name,arr[i].power);
        }
    }
}

void swap_equipment(Equipment *a,Equipment *b){
    Equipment *tmp=(a);
    *(a)=*(b);
    *(b)=*(tmp);
}

int deduplicate_keep_max(Equipment *arr,int n){
    int l=-1,i,j,cnt=0;
    for(i=0;i<n-1;i++){
        if(!strcmp(arr[i].name,arr[i+1].name)){
            l==-1?(l=i):-1;
        }else {
            if(l==-1)continue;
            for(j=l;j<i;j++){
                arr[j].is_selected=1;
                cnt++;
            }l=-1;
        }
    }
    return cnt;
}

void selection_sort_equipment(Equipment *arr,int n){
    for(int i=0;i<n-1;i++){
        int flag=i;
        for(int j=i+1;j<n;j++){
            int tmp=strcmp(arr[j].name,arr[flag].name);
            if(tmp==0){
                if(arr[j].power<arr[flag].power){
                    flag=j;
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
    Equipment list[100];
    for(i=0;i<n;i++){
        scanf("%d %31s %d",&list[i].id,list[i].name,&list[i].power);
        list[i].is_selected=0;
    }
    selection_sort_equipment(list,n);
    printf("SORTED: \n");
    print_equipment(list,n);
    int ans=n-deduplicate_keep_max(list,n);
    printf("DEDUP_COUNT:%d\n",ans);
    print_equipment(list,n);


    return 0;
}