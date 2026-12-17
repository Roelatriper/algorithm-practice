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
    quick_sort_range(arr,left,p);
    quick_sort_range(arr,p+1,right);
    return ;
}

int partition_range(Player *arr,int left,int right){
    if(arr==NULL || left>=right)return left;
    int p=left+(right-left)/2,i=left-1,j=right+1;
    Player pivot=arr[p];
    while(i<j){
        do{
            i++;
        }while(cmp_player(arr+i,&pivot)<0);
        do {
            j--;
        }while(cmp_player(arr+j,&pivot)>0);
        if(i<j)swap_players(arr+i,arr+j);
    }
    return j;
}

void swap_players(Player *a,Player *b){
    if(a==NULL || b==NULL || a==b)return ;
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
    if(arr==NULL || n<1)return ;
    const Player *p=arr;
    while(p<arr+n) {
        printf("%d %s %d\n",p->id,p->name,p->score);
        p++;
    }
}

int main(void){
    int n;
    scanf("%d",&n);
    if(n<=0){return 0;}
    Player *a=malloc(n*sizeof(Player));
    if(a==NULL)return 1;
    for(int i=0;i<n;i++){
        scanf("%d %31s %d",&a[i].id,a[i].name,&a[i].score);
    }
    quick_sort_players(a,n);
    print_players(a,n);
    free(a);a=NULL;

    return 0;
}

/*
0
->EOF
1
1 Miku 39
->1 Miku 39

50000
5 MIku 39
...
5 Miku 39
->5 Miku 39
...
5 Miku 39
(不会写sh记时计,)

4
1 Staight -30
2 Into 40
3 The 50
4 Night 60
->
4 Night 60
3 The 50
2 Into 40
1 Staight -30

6
3 Of 50
3 Course 60
4 I -20
9 Still 60
8 Love 40
7 You 40
->
3 Course 60
9 Still 60
3 Of 50
7 You 40
8 Love 40
4 I -20
*/