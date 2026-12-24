#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;          /* integer student ID */
    char name[32];   /* single-word student handle, no spaces, max 31 chars */
    int score;       /* integer score (may be negative, zero, or positive) */
} Student;

void strip_newline(char *s){
    if(s==NULL)return ;
    size_t len=strlen(s);
    if(len>=0){
        while(len>0 && (s[len-1]=='\n' || s[len-1]=='\r')){s[((len)-1)]='\0';len--;}
    }return ;

}

int analyze_text_file(const char *path, int *out_chars, int *out_lines){
    if(path==NULL || out_chars==NULL || out_lines==NULL){
        return -1;
    }
    FILE *fp=fopen(path,"r");
    if(fp==NULL)return -1;
    int ch,last_char=' ';
    *out_chars=0;*out_lines=0;
    while((ch=fgetc(fp))!=EOF){
        *(out_chars)+=1;
        if(ch=='\n')*(out_lines)+=1;
        last_char=ch;
    }if(*out_chars>0 && last_char!='\n')*(out_lines)+=1;
    fclose(fp);
    return 0;
}

int load_gradebook(const char *path, char *title, int title_size,
                   Student *arr, int max_n){
    if(path==NULL || title==NULL || title_size<=0 ||
         max_n <0 || (max_n>0 && arr==NULL))return -1;
    FILE *fp=fopen(path,"r");
    if(fp==NULL)return -1;
    title[0]='\0';
    if(fgets(title,title_size,fp)==NULL){
        fclose(fp);
        return 0;
    }else strip_newline(title);
    char line[256];
    int count=0;
    
    while(count<max_n && fgets(line,sizeof(line),fp) != NULL){
        Student tmp;
        if(sscanf(line,"%d %31s %d",&tmp.id,tmp.name,&tmp.score)==3){
            arr[count++]=tmp;
        }
    }
    fclose(fp);
    return count;
}
int save_gradebook(const char *path, const char *title,
                   const Student *arr, int n){
    if(path==NULL || title==NULL || n<0 || (n>0 && arr==NULL)){
        //printf("located\n");
        return -1;
    }   
    FILE *fp=fopen(path,"w");
    if(fp==NULL){//printf("located:flag.\n");
        return -1;}
    if(fprintf(fp,"%s\n",title)<0){
        goto flag;
    }
    const Student *a=arr;
    if(n>0){
    while(a-arr<n){
        int tmp;
        if((tmp=fprintf(fp,"%d %s %d\n",a->id,a->name,a->score))<0){
        // printf("located:%ld",a-arr); 
        // printf("%d\n",tmp);
        goto flag;
    }a+=1;
        
    }}
    fclose(fp);
    return 0;
    flag:fclose(fp);
    return -1;
}

int main(void){
    Student arr[1000];
    char in_path[256],out_path[256],title[64];
    int min_score,chars,lines;
    if(scanf("%255s %255s %d", in_path, out_path, &min_score)!=3){
        puts("INVALID INPUT");
        return 0;
    }   
    if(analyze_text_file(in_path,&chars,&lines)!=0){
        puts("OPEN ERROR");
        return 0;
    }
    int n;
    if((n=load_gradebook(in_path,title,(int)sizeof(title),arr,1000))<0){
        puts("OPEN ERROR");
        return 0;
    }
    Student passed[1000];
    int pass_count=0;
    Student *p=arr;
    while(p<arr+n){
        if((p)->score>=min_score)passed[pass_count++]=*(p);
        p++;
    }
    if(save_gradebook(out_path,title,passed,pass_count)!=0){
        puts("SAVE ERROR");
        return 0;
    }

    printf("STATS %d %d\n",chars,lines);
    printf("TITLE %s\n",title);
    printf("LOADED %d\n",n);
    printf("SAVED %d\n",pass_count);

    return 0;
}