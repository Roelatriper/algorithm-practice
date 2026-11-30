#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <cstdio>

using namespace std;
int type_1(const int &i);

bool istrue(const int& a,const int& b){
    return a < b ? true : false; 
}

int main(int argc/*core legal val:1,2,3 */,char* argv[]){
    int seed;
    if(argc==2){
        seed=atoi(argv[1]);
    }else {cout << "PLZ INPUT VALID VALUE.\n" << endl;return 0;}
    srand(seed);
    // flag:
    if(seed <= 0 || seed >= 3){
        seed%=3;
    }
    
    int redirector;
    if(seed==0)redirector=9;
    if(seed==1)redirector=5;
    if(seed==2)redirector=0;
    type_1(redirector);
    // if(type_1(redirector)){
    //     system("mkfile 0k output.txt");
    //     cout << "file isnt exist,creating...\n" << endl;
    //     goto flag;
    // }


    return 0;
}

int type_1(const int &i){
    // FILE* f_p = fopen("output.txt","w");
    // if(f_p == NULL)return 1;
    int tmp = rand() % (10-i)+1,tmp_2=rand()%(10-i)+(rand()%4)+1;
    printf("%d %d\n",tmp,tmp_2);
    vector<int> tmp_3(tmp);
    for(int times=0;times<tmp;times++){
        tmp_3[times]=rand()%100-30;
        if(i==5)tmp_3[times]=rand()%4-1;
    }
    sort(tmp_3.begin(),tmp_3.end(),istrue);
    for(int times=0;times<tmp;times++){
        printf("%d ",tmp_3[times]);
    }
    printf("\n");
    for(int times=0;times<tmp_2-1;times++){
        int tmp_4;
        if(i==0){
            if(times>=tmp_2/2) tmp_4=tmp_3[0]-rand()%10-1;
            else { tmp_4=tmp_3[tmp-1]+rand()%10+1;}
        }else if(i==5){
            tmp_4=rand()%6-2;
        }else {
             tmp_4=rand()%100-30;
            
        }printf("%d ",tmp_4);
    }printf("%d",tmp_3[tmp-1]);
    printf("\n");
    // fclose(f_p);
    return 0;
}