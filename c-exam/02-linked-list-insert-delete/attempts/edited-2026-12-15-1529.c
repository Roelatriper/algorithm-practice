#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct BookNode {
    int id;
    char title[32];
    int pages;
    struct BookNode *next;
} BookNode;

BookNode *insert_sorted(BookNode *head, int id, const char *title, int pages);
int delete_by_id(BookNode **head_ref, int target_id);
void print_list(const BookNode *head);
void free_list(BookNode **head_ref);

BookNode *insert_sorted(BookNode *head,int id,const char* title,int pages){
    BookNode *p=head,*prev=NULL;
    if(head==NULL){
        head=malloc(sizeof(BookNode));
        head->id=id;
        strcpy(head->title,title);
        head->pages=pages;
        return head;
    }
    while(p!=NULL && p->id<id){
        prev=p;
        p=p->next;
         
    }
    if(p!=NULL && p->id==id){
        strcpy(p->title,title);
        p->pages=pages;
        return head;
    }else if(prev==NULL){
        BookNode *tmp=malloc(sizeof(BookNode));
        tmp->next=head;
        tmp->id=id;
        strcpy(tmp->title,title);
        tmp->pages=pages;
        return tmp;
    }else {
        BookNode *tmp=malloc(sizeof(BookNode));
        tmp->id=id;
        strcpy(tmp->title,title);
        tmp->pages=pages;
        prev->next=tmp;
        tmp->next=p;
        return head;
    }
}

int delete_by_id(BookNode **head_ref, int target_id){
    if(head_ref==NULL || *head_ref==NULL)return 0;
    BookNode *p=*head_ref,*prev=NULL;
    
    while(p!=NULL){
        if(p->id==target_id){
            if(prev==NULL){
                BookNode *tmp = (*head_ref)->next;                                                                                                                                                                 
                free(*head_ref);                                                                                                                                                                                   
                *head_ref = tmp;    
                return 1;
            }else {
                prev->next=p->next;
                free(p);
                return 1;    
            }
        }else {
            prev=p;
            p=p->next;
        }
    }
    return 0;
}

void print_list(const BookNode *head){
    const BookNode *p=head;
    if(head==NULL){
        printf("EMPTY\n");
        return ;
    }
    while(p!=NULL){
        printf("%d %s %d\n",p->id,p->title,p->pages);
        p=p->next;
    }return ;
}

void free_list(BookNode **head_ref){
    if(head_ref==NULL)return ;
    BookNode *p=*head_ref;
    
    while(p!=NULL){
        BookNode *tmp=p->next;
        free(p);
        p=tmp;
    }
    *head_ref=NULL;
    return ;
}

int main(void){
    int m;
    scanf("%d",&m);
    BookNode *head=NULL;
    for(int i=0;i<m;i++){
        char a[4];
        scanf("%3s",a);
        if(a[0]=='I'){
            BookNode insert;
            scanf("%d %31s %d",&insert.id,insert.title,&insert.pages);
            head=insert_sorted(head,insert.id,insert.title,insert.pages);
        }else if(a[0]=='D'){
            int tmp;
            scanf("%d",&tmp);
            int ok=delete_by_id(&head,tmp);
            if(ok==1)printf("DELETED %d\n",tmp);
            if(ok==0)printf("NOT FOUND %d\n",tmp);
        }else if(a[0]=='P'){
                print_list(head);
        }else continue;
    }

    free_list(&head);

    return 0;
}