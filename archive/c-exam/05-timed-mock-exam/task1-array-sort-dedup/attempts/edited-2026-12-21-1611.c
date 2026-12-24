#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;          /* integer station ID */
    char zone[32];   /* single-word zone name, no spaces, max 31 chars */
    int temp;        /* temperature in tenths of C (may be negative, zero, or positive) */
} Station;



void swap_station(Station *a, Station *b){
    if(a==NULL || b== NULL || a==b)return ;
    Station tmp=*a;
    *a=*b;
    *b=tmp;
    return ;
}
int cmp_station(const Station *a, const Station *b){
    int chk=strcmp(a->zone,b->zone);
    if(chk==0){
        if(a->temp==b->temp){
            if(a->id>b->id){
                return 1;
            }else if(a->id<b->id)return -1;
            else return 0;
        }else if(a->temp>b->temp){
            return 1;
        }else return -1;
    }else return chk;
    //not absolute 1/-1.

}



void partition_range(Station *arr,int left,int right){
    if(arr==NULL || left>=right)return ;
    int i=left-1,j=right+1,mid=left+(right-left)/2;
    Station pivot=arr[mid];
    while(i<j){
        do{
            i++;
        }while(cmp_station(arr+i,&pivot)<0);
        do {
            j--;
        }while(cmp_station(arr+j,&pivot)>0);
        if(i<j)swap_station(arr+i,arr+j);
    }
    partition_range(arr,left,j);
    partition_range(arr,j+1,right);
}

void quick_sort_stations(Station *arr, int n){
    if(n<=1 || arr==NULL)return ;
    partition_range(arr,0,n-1);
}

int deduplicate_keep_max_temp(Station *arr, int n){
    int ans=0;
    if (arr == NULL || n <= 0) return 0;
    if(n==1)return ++ans;
    for(int i=0;i<n-1;i++){
        if(strcmp((arr+i)->zone,(arr+i+1)->zone)){
            arr[ans++]=arr[i];
        }
    }arr[ans++]=arr[n-1];
    return ans;
}

void print_stations(const Station *arr, int n){
    if(arr==NULL || n<=0){
        return ;
    }
    const Station *p=arr;
    while(p<arr+n){
        printf("%d %s %d\n",p->id,p->zone,p->temp);
        p++;
    }
}


int main(void){
    int n,chk;
    chk=scanf("%d",&n);
    if(chk!=1 || n<0){
        printf("INVALID INPUT\n");
        return 0;
    }
    
    Station *a=malloc(n*sizeof(Station));// warning: 第 95 行建议写成 Station *a = NULL; if (n > 0) { a = malloc((size_t)n * sizeof(Station)); if (a == NULL) return 1; ... }——防止 Dev-C++/MinGW 下 malloc(0) 返回 NULL 时误跳 goto ends 漏打印       
  //SORTED: 和 PEAK_COUNT: 0（第 11～14 行未用的 struct node 也可删掉
    if(a==NULL)goto ends;
    for(int i=0;i<n;i++){
        chk=scanf("%d %31s %d",&a[i].id,a[i].zone,&a[i].temp);
        if(chk!=3){
            printf("INVALID INPUT\n");
            goto ends;
        }
    }
    puts("SORTED:");
    quick_sort_stations(a,n);
    print_stations(a,n);
    int m=deduplicate_keep_max_temp(a,n);
    printf("PEAK_COUNT: %d\n",m);
    print_stations(a,m);


    ends:
    free(a);
    a=NULL;
    return 0;
}
