#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;          /* integer student ID */
    char name[32];   /* single-word handle, no spaces, max 31 chars */
    int score;       /* integer score (may be negative, zero, or positive) */
} Record;

typedef struct Node {
    Record data;
    struct Node *next;
} Node;

void strip_newline(char *s);
Node *insert_sorted(Node *head, Record rec);
Node *find_by_id(Node *head, int target_id);
int delete_by_id(Node **head_ref, int target_id);
void free_list(Node **head_ref);
int load_list_from_file(const char *path, char *title, int title_size,
                        Node **head_ref);
void sort_records(Record *arr, int n);
int save_records_to_file(const char *path, const char *title,
                         const Record *arr, int n);
void partition_range(Record *arr,Record *tmp,int left,int right);

void strip_newline(char *s){
    if(s==NULL)return ;
    size_t tmp=strlen(s);
    
    while(tmp>0 && (s[tmp-1]=='\r' || s[tmp-1]=='\n')){
        s[--tmp]='\0';
    }return ;
}

Node *insert_sorted(Node *head, Record rec){
    Node *p=head,*prev=NULL;
    if(head==NULL){
        p=malloc(sizeof(Node));
        if(p==NULL)return head;
        p->data=rec;
        p->next=NULL;
        return p;   
    }else while(p!=NULL){
        if(p->data.id==rec.id){
            p->data=rec;
            return head;
        }else {
            if(p->data.id>rec.id && prev!=NULL){
                Node *tmp=malloc(sizeof(Node));
                if(tmp==NULL)return head; 
                prev->next=tmp;
                (tmp)->data=rec;
                tmp->next=p;
                return head;
            }else if(p->data.id>rec.id && prev==NULL){
                Node *tmp=malloc(sizeof(Node));
                if(tmp==NULL)return head;
                tmp->data=rec;
                tmp->next=head;
                return tmp;
            }
        }
        prev=p;
        p=p->next;
    }
    p=malloc(sizeof(Node));
    if(p==NULL)return head;
    p->data=rec;
    prev->next=p;
    p->next=NULL;
    return head;
    
}

Node *find_by_id(Node *head, int target_id){
    Node *p=head;
    while(p!=NULL){
        if(p->data.id==target_id)return p;
        p=p->next;
    }return NULL;
}

int delete_by_id(Node **head_ref, int target_id){
    if(head_ref==NULL || *head_ref==NULL){
        return 0;
    }
    Node *p=*head_ref,*prev=NULL;
    while((p)!=NULL){
        if(p->data.id==target_id){
            /*paused at 1833. continued at 1841.*/
            if(prev==NULL){
                prev=p->next;
                free(p);
                *head_ref=prev;
                // printf("prev\n");
                return 1;
            }else {
                prev->next=p->next;
                free(p);
                // printf("else\n");
                return 1;
            }
        }else if(p->data.id>target_id){
            // printf("huh\n");
            return 0;
        }
        prev=p;
        p=p->next;
    }
    return 0;
}

void free_list(Node **head_ref){
    if(head_ref==NULL)return ;
    Node *p=*head_ref;
    while(p!=NULL){
        Node *tmp=p;
        p=p->next;
        free(tmp);
        tmp=NULL;
    }  *head_ref=NULL;
    return ;

}

int load_list_from_file(const char *path, char *title, int title_size,
                        Node **head_ref){
                            if(path==NULL || title==NULL || title_size<=0 || head_ref==NULL){
                                return -1;
                            }
                            FILE *fp=fopen(path,"r");
                            if(fp==NULL)return -1;
                            free_list(head_ref);
                            title[0]='\0';
                            if(fgets(title,title_size,fp)==NULL){
                                fclose(fp);
                                return 0;
                            }strip_newline(title);
                            char line[256];
                            int n=0;
                            while(fgets(line,(int)sizeof(line),fp)!=NULL){
                                Record rec;
                                int chk=sscanf(line, "%d %31s %d",&rec.id,rec.name,&rec.score);
                                if(chk==3){
                                    *head_ref=insert_sorted(*head_ref,rec);
                                }
                            }fclose(fp);
                            Node *p=*head_ref;
                            while(p!=NULL){
                                n++;
                                p=p->next;
                            }return n;
}

void sort_records(Record *arr, int n){
    if(arr==NULL || n<=1)return ;
    Record *tmp=malloc(n*sizeof(Record));
    if(tmp==NULL)return ;
    partition_range(arr,tmp,0,n-1);
    free(tmp);
}

int cmp_value(const void *a,const void *b){
    const Record *cmp_a=a;
    const Record *cmp_b=b;
    if(cmp_a->score==cmp_b->score){
        if(cmp_a->id<cmp_b->id){
            return -1;
        }else if(cmp_a->id==cmp_b->id){
            return 0;
        }else return 1;
    }else {
        if(cmp_a->score<cmp_b->score)return 1;
        else return -1;
    }
}

void partition_range(Record *arr,Record *tmp,int left,int right){
    if(arr==NULL || left>=right)return ;
    int mid=left+(right-left)/2;
    partition_range(arr,tmp,left,mid);
    partition_range(arr,tmp,mid+1,right);
    int i=left,j=mid+1,k=left;
    while(i<=mid && j<=right){
        if(cmp_value(arr+i,arr+j)<=0){
            tmp[k++]=arr[i++];
        }else {
            tmp[k++]=arr[j++];
        }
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

// void swap_value(void* a,void* b){
//     if(a==NULL || b==NULL)return ;
//     else {
//         Record tmp=*(Record*)a;
//         *(Record*)a=*(Record*)b;
//         *(Record*)b=tmp;
//     }return ;
// }

int save_records_to_file(const char *path, const char *title,
                         const Record *arr, int n){
                        if(path==NULL || title==NULL || n<0 || (n>0 && arr==NULL))return -1;
                        FILE *fp=fopen(path,"w");
                        if(fp==NULL)return -1;
                        int chk=fprintf(fp,"%s\n",title);
                        if(chk<0){fclose(fp);return -1;}
                        const Record *p=arr;
                        if(n>0){
                            while(p<arr+n){
                            // printf("%ld\n",p-arr);
                            chk=fprintf(fp,"%d %s %d\n",p->id,p->name,p->score);
                            if(chk<0){fclose(fp);return -1;}
                            p++;
                        }
                        }chk=fclose(fp);
                        if(chk!=0)return -1;
                        return 0;
                        }

int main(void){
    char in_path[256],out_path[256];
    int m;
    int chk=scanf("%255s %255s",in_path,out_path);
    if(chk!=2){
        puts("INVALID INPUT");
        return 0;
    }
    char title[64];
    Node *head=NULL;
    chk=load_list_from_file(in_path,title,(int)sizeof(title),&head);
    if(chk<0){
        puts("OPEN ERROR");
        return 0;
    }
    printf("TITLE %s\n",title);
    printf("LOADED %d\n",chk/*remaining. */);
    int n=chk;
    chk=scanf("%d",&m);
    if(chk!=1 || m<0){
        flag:printf("INVALID INPUT\n");
        free_list(&head);
        return 0;
    }
    for(int i=0;i<m;i++){
        char a[5];
        int id;
        Record tmp;
        const Node *p=head;
        n=0;
        while(p!=NULL){
            n++;
            p=p->next;
            // printf("here?\n");
        }
        Node *ttmp;
        scanf("%4s",a);
        switch(a[0]){
            case 'I':
                scanf("%d %31s %d",&tmp.id,tmp.name,&tmp.score);
                head=insert_sorted(head,tmp);
                break;
            case 'D':
                scanf("%d",&id);
                // printf("HEre?\n");
                if(delete_by_id(&head,id)){printf("DELETED %d\n",id);break;}
                printf("NOT FOUND %d\n",id);
                break;
            case 'F':
                scanf("%d",&id);
                if((ttmp=find_by_id(head,id))==NULL){
                    printf("NOT FOUND %d\n",id);
                    break;
                }printf("FOUND %d %s %d\n",ttmp->data.id,ttmp->data.name,ttmp->data.score);
                break;
            case 'L':
                if(head==NULL){
                    puts("EMPTY");
                    break;
                }else {
                    ttmp=head;
                    while(ttmp!=NULL){
                        printf("%d %s %d\n",ttmp->data.id,ttmp->data.name,ttmp->data.score);
                        ttmp=ttmp->next;
                    }
                }
                break;
            case 'R':
                if(n<=0 || head==NULL){
                    printf("EMPTY\n");
                    break;
                }Record *tmp_array=malloc(n*sizeof(Record));
                int i=0,n=0;
                p=head;
                while(p!=NULL){
                    tmp_array[i++]=p->data;
                    p=p->next;
                    n++;
                }
                // printf("n:%d",n);
                sort_records(tmp_array,n);
                const Record* np=tmp_array;
                while(np<tmp_array+n){
                    printf("%d %s %d\n",np->id,np->name,np->score);
                    np++;
                }
                free(tmp_array);
                break;
            default:
                goto flag;
        }

    }
    Record *arr=NULL;
    Node *p=head;
    n=0;
    while(p!=NULL){
        n++;
        p=p->next;
        // printf("here?\n");
    }
    // printf("n:%d",n);
    if(n>0){
        arr=malloc(n*sizeof(Record));
        const Node *p=head;
        int i=0;
        while(p!=NULL){
            *(arr+i)=p->data;
            i++;
            p=p->next;
        }
    }sort_records(arr,n);
    if(save_records_to_file(out_path,title,arr,n)==0)printf("SAVED %d\n",n);
    else printf("SAVE ERROR\n");
    free(arr);
    free_list(&head);
    

    return 0;
}

/*
/dev/null c-exam/04-file-io-and-integrated/integrated/tests/sample_out.txt 4
LIST
FIND 3
DEL 101
DEL 101
->
TITLE 
LOADED 0
EMPTY
NOT FOUND 3
NOT FOUND 101
NOT FOUND 101
SAVED 0

c-exam/04-file-io-and-integrated/integrated/tests/sample_in.txt .build/integrated_out.txt
6
DEL 101
DEL 102
DEl 103
DEl 104
LIST
RANK
->EMPTY
EMPTY
SAVED 0

c-exam/04-file-io-and-integrated/integrated/tests/sample_in.txt /dev/1.txt 4
LIST
FIND 3
DEL 101
RANK
->
TITLE CS101 Final Roster
LOADED 4
101 Alice 92
102 Bob 85
103 Carol 85
104 Dave 60
NOT FOUND 3
DELETED 101
102 Bob 85
103 Carol 85
104 Dave 60
SAVE ERROR

*/