#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;          /* integer station ID */
    char zone[32];   /* single-word zone name, no spaces, max 31 chars */
    int temp;        /* temperature in tenths of C (may be negative, zero, or positive) */
} Station;

typedef struct StationNode {
    Station data;
    struct StationNode *next;
} StationNode;

void strip_newline(char *s){
    if(s==NULL){
        return ;
    }
    size_t t=strlen(s);
    while(t>0 && (s[t-1]=='\n' || s[t-1]=='\r')){
        s[--t]='\0';
    }
}
int count_file_stats(const char *path, int *out_chars, int *out_lines){
    if(path==NULL || out_chars==NULL || out_lines==NULL)return -1;
    FILE *fp=fopen(path,"r");
    if(fp==NULL)return -1;
    int tmp,prev_tmp;
    *out_lines=0;
    while(tmp=fgetc(fp)!=EOF){
        *out_chars++;
        if(tmp=='\n')*out_lines++;
        prev_tmp=tmp;
    }if(prev_tmp=='\n')*out_lines++;
    fclose(fp);
    return 0;
}
StationNode *insert_sorted(StationNode *head, Station st){
    StationNode *p=head,*prev=NULL;
    while(p!=NULL){
        if(p->data.id==st.id){
            p->data=st;
            return head;
        }else if(p->data.id>st.id){
            StationNode *tmp=malloc(sizeof(StationNode));
            prev->next=tmp;
            tmp->next=p;
            tmp->data=st;
        }
        p=p->next;
    }
    if(prev==NULL){
        StationNode *tmp=malloc(sizeof(StationNode));
        tmp->data=st;
        tmp->next=NULL;
        return tmp;
    }else {
        StationNode *tmp=malloc(sizeof(StationNode));
        p->next=tmp;
        tmp->next=NULL;
        tmp->data=st;
        return head;
    }
}
StationNode *find_by_id(StationNode *head, int target_id){
    StationNode *p=head;
    while(p!=NULL){
        if(p->data.id==target_id){
            return p;
        }else if(p->data.id>target_id){
            return NULL;
        }
        p=p->next;
    }
    return NULL;
    
}
int delete_by_id(StationNode **head_ref, int target_id);
void free_list(StationNode **head_ref);
int load_stations_from_file(const char *path, char *header, int header_size,
                            StationNode **head_ref);
int save_list_to_file(const char *path, const char *header,
                      const StationNode *head);

int main(){
    char in_path[256],out_path[256];
    int chars,lines;
    int chk=scanf("%255s %255s",in_path,out_path),m;
    if(chk!=2){
        printf("INVALID INPUT.\n");
        return 0;
    }
    chk=count_file_stats(in_path,&chars,&lines);
    if(chk!=0){
        printf("OPEN ERROR\n");
        return 0;
    }
    char header[64];
    StationNode *head=NULL;
    chk=load_stations_from_file(in_path,header,(int)sizeof(header),&head);
    if(chk<0){
        puts("OPEN ERROR");
        return 0;
    }
    printf("STATS %d %d\n",chars,lines);
    printf("HEADER %s",header);
    printf("LOADED %d",chk);
    scanf("%d",&m);
    for(int i=0;i<m;i++){
        char str[5];
        scanf("%4s",str);
        switch(str[0]){
            case 'I':
                Station tmp;
                scanf("%d %31s %d",&tmp.id,tmp.zone,&tmp.temp);
                head=insert_sorted(head,tmp);
                break;
            case 'D':

            case 'F':

            case 'L':

            default:
                printf("INVALID INPUT\n");
                goto ends;
        }
    }


    ends:
    free_list(&head);
    return 0;
}