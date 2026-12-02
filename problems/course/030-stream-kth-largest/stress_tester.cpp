#include <iostream>
#include <cstdlib>
#include <cstdio>
#include <ctime>
#include <algorithm>

using namespace std;

int main(int argc,char *argv[]){
    if(argc!=2){cout << "invaild input.\n";return 0;}
    else {
        ios::sync_with_stdio(false);
        int tmp=atoi(argv[1]);
        srand(tmp);
        if(tmp%3==0){
            int n=rand()%10+1,k=0;
            cout << n << " " << k << endl;
            for(int i=0;i<n;i++){
                cout << rand()%20 << " ";
            }cout << endl;
        }else if(tmp%3==1){
            int n=rand()%100+1,k=n;
            cout << n << " " << k << endl;
            for(int i=0;i<n;i++){
                cout << rand()%20-10 << " ";
            }cout << endl;
        }else if(tmp%3==2){
            int n=rand()%50+1,k=rand()%50+1;
            cout << n << " " << k << endl;
            for(int i=0;i<n;i++){
                cout << rand()%7-3 << " ";
            }cout << endl;
        }
    }

    return 0;
}

