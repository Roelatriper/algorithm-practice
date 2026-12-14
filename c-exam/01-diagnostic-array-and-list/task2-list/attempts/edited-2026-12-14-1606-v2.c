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
        flag:;
        while(0);
        EquipNode *node=malloc(sizeof(EquipNode));
        if(node==NULL) goto flag;
        scanf("%d",&node->id);
        scanf("%31s",node->model);
        scanf("%d",&node->power);
        node->next=NULL;
        if(head==NULL){
            head=node;
            tail=node;
        }else {
            tail->next=node;
            tail=node;
        }        
    }
    if(n<=0)return NULL;
    return head;
}

EquipNode *find_by_id(EquipNode *head,int target_id){
    EquipNode *p=head;
    while(p!=NULL){
        // printf("%d",p->id);
        if(p->id==target_id){
            return p;
        }else {
            p=p->next;
        }
    }
    return NULL;
}

void free_list(EquipNode *head){
    // if(head->next==NULL){
    //     free(head);
    //     head=NULL;
    //     return ;
    // }else {
    //     free_list(head->next);
    //     free(head);
    //     head=NULL;
    //     return ;
    // }
    EquipNode *p=head;
    while(p!=NULL){
        EquipNode *next=p->next;
        free(p);
        p=next;
    }
    return ;
}

int main(void){
    int n;
    scanf("%d",&n);
    EquipNode *head=create_list(n);
    int t;
    scanf("%d",&t);
    for(int i=0;i<t;i++){
        int tmp;
        scanf("%d",&tmp);
        if(head==NULL){
            // printf("NULL\n");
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