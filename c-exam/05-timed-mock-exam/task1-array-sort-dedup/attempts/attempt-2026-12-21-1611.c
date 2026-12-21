#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;          /* integer station ID */
    char zone[32];   /* single-word zone name, no spaces, max 31 chars */
    int temp;        /* temperature in tenths of C (may be negative, zero, or positive) */
} Station;

typedef struct node{
    Station a;
    struct node *next;
}node;

// void swap_station(Station *a, Station *b){
//     if(a==NULL || b== NULL || a==b)return ;
//     Station tmp=*a;
//     *a=*b;
//     *b=tmp;
//     return ;
// }
int cmp_station(const Station *a, const Station *b){
    int chk=strcmp(a->zone,b->zone);
    if(chk==0){
        if(a->temp==b->temp){
            if(a->id>b->id){
                return -1;
            }else if(a->id<b->id)return 1;
            else return 0;
        }else if(a->temp>b->temp){
            return -1;
        }else return 1;
    }else return -chk;
    //not absolute 1/-1.

}


void partition_range(Station *arr,Station *tmp,int left,int right){
    if(arr==NULL || left>=right){
        return ;
    }int mid=left+(right-left)/2;
    partition_range(arr,tmp,left,mid);
    partition_range(arr,tmp,mid+1,right);
    int i,j,k;
    i=left;j=mid+1;k=left;
    while(i<=mid && j<=right){
        if(cmp_station(arr+i,arr+j)>=0){
            tmp[k++]=arr[i++];
        }else tmp[k++]=arr[j++];
    }
    while(i<=mid){
        tmp[k++]=arr[i++];
    }
    while(j<=right){
        tmp[k++]=arr[j++];
    }
    for(int i=left;i<=right;i++){
        arr[i]=tmp[i];
    }
}




int deduplicate_keep_max_temp(Station *arr, int n){
    if(arr==NULL || n<=0)return 0;
    node *head=NULL;
    node *p=head,*prev=NULL;
    for(int i=0;i<n;i++){
        p=head;
        int chk=0;
        while(p!=NULL){
            // printf("%d\n",i);
            if(strcmp(p->a.zone,arr[i].zone)==0){
                if(arr[i].temp>=p->a.temp){
                    p->a=arr[i];
                }
                chk=1;
                break;
            }else {prev=p;p=p->next;}
        }
        if(chk==1)continue;
        if(prev==NULL){
            head=malloc(sizeof(node));
            head->a=arr[i];
            head->next=NULL;
        }
        else {
            p=malloc(sizeof(node));
            prev->next=p;
            p->next=NULL;
            p->a=arr[i];
        }
    }
    int ans=0;p=head;
    while(p!=NULL){
        arr[ans++]=p->a;
        p=p->next;
    }return ans;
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
void quick_sort_stations(Station *arr, int n){
    if(arr==NULL || n<=1){
        return ;
    }
    Station *tmp=malloc(n*sizeof(Station));
    if(tmp==NULL){puts("MEM ERROR");return ;}
    partition_range(arr,tmp,0,n-1);
    free(tmp);
}

int main(void){
    int n,chk;
    chk=scanf("%d",&n);
    if(chk!=1 || n<0){
        printf("INVALID INPUT.\n");
        return 0;
    }
    Station *a=malloc(n*sizeof(Station));
    if(a==NULL)goto ends;
    for(int i=0;i<n;i++){
        chk=scanf("%d %31s %d",&a[i].id,a[i].zone,&a[i].temp);
        if(chk!=3){
            printf("INVALID INPUT.\n");
            goto ends;
        }
    }
    puts("SORTED: ");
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
