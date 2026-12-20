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

void strip_newline(char *s){
    if(s==NULL)return ;
    size_t tmp=strlen(s);
    
    while(tmp>=0 && (s[tmp]=='\r' || s[tmp]=='\n')){
        s[tmp--]='\0';
    }return ;
}

Node *insert_sorted(Node *head, Record rec){
    Node *p=head,*prev=NULL;
    while(p!=NULL){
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
    Node *tmp=malloc(sizeof(Node));
    if(tmp==NULL)return head; 
    prev->next=tmp;
    (tmp)->data=rec;
    tmp->next=p;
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
                return 0;
            }else {
                Node *tmp=p;
                prev->next=p->next;
                free(p);
                return 0;
            }
        }else if(p->data.id>target_id){
            return NULL;
        }
    }
}

void free_list(Node **head_ref){
    Node *p=*head_ref;
    while(p!=NULL){
        Node *tmp=p;
        p=p->next;
        free(tmp);
        tmp=NULL;
    }return ;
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
    Record *tmp=malloc(n*sizeof(Record));
    partition_range(arr,tmp,0,n);
}

int cmp_value(const void *a,const void *b){
    const Record *cmp_a=a;
    const Record *cmp_b=b;
    if(cmp_a->id==cmp_b->id){
        if(cmp_a->score>cmp_b->score){
            return -1;
        }else if(cmp_a->score==cmp_b->score){
            return 0;
        }else return 1;
    }else {
        if(cmp_a->id>cmp_b->id)return 1;
        else return -1;
    }
}

void partition_range(Record *arr,Record *tmp,int left,int right){
    if(arr==NULL || left>=right)return ;
    int mid=left+(left+right)/2;
    Record mt=arr[mid];
    partition_range(arr,tmp,left,mid);
    partition_range(arr,tmp,mid+1,right);
    int i=left,j=mid+1;
    while(i<mid && cmp_value(arr+i,&mt)<=0){
        tmp[i]=arr[i];
        i++;
    }
    while(j>mid && cmp_value(arr+j,&mt)<=0){
        tmp[j]=arr[j];
        j--;
    }
    while(i<=j){
        tmp[i]=cmp_value(arr+i,arr+j)>0?arr[i++]:arr[j--];
    }
    for(int i=left;i<right;i++){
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
                        fprintf(fp,"%s\n",title);
                        const Record *p=arr;
                        while(p<arr+n){
                            int chk=fprintf(fp,"%d %s %d\n",p->id,p->name,p->score);
                            if(chk<0)return -1;
                            p++;
                        }int chk=fclose(fp);
                        if(chk!=0)return -1;
                        return 0;
                        }

int main(){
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
    printf("LOADED %s\n",chk/*remaining. */);
    int n=chk;
    chk=scanf("%d",&m);
    if(chk!=1 || m<0){
        flag:printf("INVALID INPUT");
        free_list(&head);
        return 0;
    }
    for(int i=0;i<m;i++){
        char a[5];
        int id;
        Record tmp;
        Node *ttmp;
        scanf("%4s",&a);
        switch(a[0]){
            case 'I':
                scanf("%d %31s %d",&tmp.id,tmp.name,&tmp.score);
                head=insert_sorted(head,tmp);
                n++;  
                break;
            case 'D':
                scanf("%d",&id);
                if(delete_by_id(&head,id)){printf("DELETED %d\n",id);break;}
                printf("NOT FOUND %d\n",id);
                n--;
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
                        printf("%d %s %d",ttmp->data.id,ttmp->data.name,ttmp->data.score);
                        ttmp=ttmp->next;
                    }
                }
                break;
            case 'R':
                if(n<=0 || head==NULL){
                    printf("EMPTY\n");
                }Record *tmp_array=malloc(n*sizeof(Record));
                const Node *p=head;
                int i=0;
                while(p!=NULL){
                    *(tmp_array+i)=p->data;
                    p=p->next;
                }
                sort_records(tmp_array,n);
                for(int i=0;i<n;i++){
                    printf("%d %s %d\n",tmp_array[i].id,tmp_array[i].name,tmp_array[i].score);
                }
                free(tmp_array);
            default:
                goto flag;
        }

    }
    Record *arr=NULL;
    if(n>0){
        arr=malloc(n*sizeof(Record));
        const Node *p=head;
        int i=0;
        while(p!=NULL){
            *(arr+i)=p->data;
            p=p->next;
        }
    }sort_records(arr,n);
    save_records_to_file(out_path,title,arr,n);
    free(arr);
    free_list(&head);
    

    return 0;
}