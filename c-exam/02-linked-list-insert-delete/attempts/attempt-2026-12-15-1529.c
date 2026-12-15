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
    BookNode *p=head,*prev=NULL,*flag=NULL,*flag_prev=NULL;
    int flags=0;
    while(p!=NULL){
        if(p->id==id){
            strcpy(p->title,title);
            p->pages=pages;
            return head;
        }else {
            if(flags==0 && p->id>flag->id){
                flag=p;
                flag_prev=prev;
                flags=1;
            }
        }prev=p;
        p=p->next;
        if(flag_prev==NULL){
            p=malloc(sizeof(BookNode));
            if(p==NULL)return head;
            p->next=head;
            p->id=id;
            strcpy(p->title,title);
            p->pages=pages;
            return p;
        }else {
            p=malloc(sizeof(BookNode));
            if(p==NULL){
                return head;
            }
            flag_prev->next=p;
            p->next=flag;
            p->id=id;
            strcpy(p->title,title);
            p->pages=pages;
            return head;
        }
    }
    return 0;
}

int delete_by_id(BookNode **head_ref, int target_id){
    BookNode *p=*head_ref,*prev=NULL;
    if(head_ref==NULL || *head_ref==NULL)return 0;
    else while(p!=NULL){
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
    BookNode *p=*head_ref;
    while(p!=NULL){
        BookNode *tmp=p->next;
        free(p);
        p=tmp;
    }return ;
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