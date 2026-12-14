#include <stdio.h>
#include <stdlib.h>
typedef struct EquipNode {
    int id;
    char model[32];
    int power;
    struct EquipNode *next;
} EquipNode;

EquipNode *create_list(int n);
EquipNode *find_by_id(EquipNode *head, int target_id);
void free_list(EquipNode *head);

EquipNode *create_list(int n){
    EquipNode *head=NULL,*tail=head;
    for(int i=0;i<n;i++){
        scanf("%d",&tail->id);
        scanf("%31s",tail->model);
        scanf("%d",&tail->power);
        tail->next=malloc(sizeof(EquipNode));
        tail=tail->next;
        tail->next=NULL;
    }
    if(n<=0)return NULL;
    return head;
}

EquipNode *find_by_id(EquipNode *head,int target_id){
    // EquipNode *p=head;
    // while(p!=NULL){
    //     if(p->id==target_id){
    //         return p;
    //     }else {
    //         p=p->next;
    //     }
    // }
    // return NULL;
    EquipNode *p=head;
    while(p!=NULL){
        EquipNode *next=p->next;
        free(p);
        p=next;
    }
    return ;
}

void free_list(EquipNode *head){
    if(head->next==NULL){
        free(head);
        head=NULL;
        return ;
    }else {
        free_list(head->next);
        free(head);
        head=NULL;
        return ;
    }

}

int main(){
    int n;
    scanf("%d",&n);
    EquipNode *head=create_list(n);
    int t;
    scanf("%d",&t);
    for(int i=0;i<t;i++){
        int tmp;
        scanf("%d",&tmp);
        if(head==NULL){
            printf("NOT FOUND\n");
            continue;
        }
        EquipNode *res=find_by_id(head,tmp);
        if(res==NULL){
            printf("NOT FOUND\n");
        }else {
            printf("FOUND: %d %s %d\n",res->id,res->model,res->power);
        }
    }


    free_list(head);
    head=NULL;

    return 0;
}