#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,k;
    long long sums=0,calc=0;
    cin >> n >> k;
    priority_queue<int,vector<int> > pq;
    for(int i=0;i<n;i++){
        int tmp;
        cin >> tmp;   
        if(k==0){
            cout << "0\n";
            continue;
        } calc++;
        if(calc<k){
            cout << "NA\n";
            pq.push(tmp);
            sums+=tmp;
        }else {
            if(calc==k+1){
                calc--;
                if(pq.top()>tmp){
                    sums-=pq.top();
                    pq.pop();
                    // cout << "cut off:" << i << "\n";
                    sums+=tmp;
                    pq.push(tmp);
                    cout << sums << "\n";
                }else {
                    cout << sums << "\n";
                    continue;
                }
            }else {
                sums+=tmp;
                pq.push(tmp);
                cout << sums << "\n";
            }
            
        }
        // cout << i+1 << ":CALC:" << calc << "\n";
    } 



    return 0;
}

/*
4 0
1 1 4 5->NA*4;边界
5 5
32 43 54 11 -324-> NA*4 -184 负数->n=k
4 2
10^9 10^9 10^9-1 10^9-2->NA 10^9*2 10^9*2-1 10^9*2-3 32位整数上限
5 3
1 2 3 2 1-> NA NA 6 5 4 防止滑动窗口

*/