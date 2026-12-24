#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;          /* integer participant ID */
    char name[32];   /* single-word handle, no spaces, max 31 chars */
    int score;       /* integer score (may be negative, zero, or positive) */
} Player;

int cmp_player(const Player *a, const Player *b);
void swap_players(Player *a, Player *b);
int partition_range(Player *arr, int left, int right);
void quick_sort_range(Player *arr, int left, int right);
void quick_sort_players(Player *arr, int n);
void print_players(const Player *arr, int n);

void quick_sort_players(Player *arr,int n){
    if(arr==NULL || n<=1)return ;
    quick_sort_range(arr,0,n-1);
}

void quick_sort_range(Player *arr,int left,int right){
    if(arr==NULL || left>=right)return ;
    int p=partition_range(arr,left,right);
    int i=left-1,j=right+1;
    do{
        i++;
    }while(cmp_player(arr+i,arr+p)<0);
    do {
        j--;
    }while(cmp_player(arr+j,arr+p)>0);
    swap_players(arr+i,arr+j);
    if(i<=j)quick_sort_range(arr,i,j);
    return ;
}

int partition_range(Player *arr,int left,int right){
    if(arr==NULL || left>=right)return left;
    return left+(right-left)/2;
}

void swap_players(Player *a,Player *b){
    Player tmp=*a;
    // printf("before:%d %d\n",a->id,b->id);
    *a=*b;
    *b=tmp;
    // printf("now:%d %d\n",a->id,b->id);
    return ;
}

int cmp_player(const Player *a,const Player *b){
    if(a->score>b->score)return -1;
    else if(a->score==b->score){
        if(a->id<b->id)return -1;
        else if(a->id==b->id)return 0;
        else return 1;
    }else {
        return 1;
    }
}
void print_players(const Player *arr, int n){
    // printf("\n");
    // for(int i=0;i<n;i++){
    //     printf("%d %s %d\n",arr[i].id,arr[i].name,arr[i].score);
    // }
    const Player *p=arr;
    do {
        printf("%d %s %d\n",p->id,p->name,p->score);
        p++;
    }while(p==arr+n?0:1);
}

int main(void){
    int n;
    scanf("%d",&n);
    if(n==0){return 0;}
    Player *a=malloc(n*sizeof(Player));
    for(int i=0;i<n;i++){
        scanf("%d %31s %d",&a[i].id,a[i].name,&a[i].score);
    }
    quick_sort_players(a,n);
    print_players(a,n);
    free(a);a=NULL;
    
    return 0;
}