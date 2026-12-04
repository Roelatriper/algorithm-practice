#include <iostream>
#include <vector>
#include <cstdlib>
#include <queue>

using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,k,tmp;
    cin >> n >> k;
    priority_queue<int,vector<int>,greater<int> > a;
    for(int i=0;i<n;i++){
        cin >> tmp;
        a.push(tmp);
        if(k==0){cout << "NA\n";continue;}
        if(i+1<k){
            cout << "NA\n";   
        }else {
            if((int)a.size()==k+1)a.pop();
            cout << a.top() << "\n";
        }
    }


    return 0;
}