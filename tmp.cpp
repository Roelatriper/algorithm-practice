#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int cmp(const void *a,const void *b){
  return strcmp(*(const char**)a,*(const char**)b);
}

int main(){
  char *name[]={"Follow me","BASIC","Great Wall","FORTRAN","Computer "};
  //qsort(name,5,sizeof(name[0]),cmp);
  //printf("The sorted strings are:\n");
  for(int i=0;i<4;i++){
    int flag=i;
    for(int j=i+1;j<5;j++){
      if(cmp(name+flag,name+j)>0){
        flag=j;
      }
    }char *tmp;
  	tmp=*(name+i);
    *(name+i)=*(name+flag);
    *(name+flag)=tmp;
  //  strcpy(tmp,name[i]);
  // strcpy(name[i],name[flag]);
  //  strcpy(name[flag],tmp);
  }
  for(int i=0;i<5;i++){
    printf("%s\n",*(name+i));
  }
 
  return 0;
}