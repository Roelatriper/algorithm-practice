#include <iostream>
#include <vector>
#include <queue>
#include <functional>

using namespace std;
typedef priority_queue<int,vector<int>,greater<int> > pq_;

int main(){
    ios::sync_with_stdio(false);
    int n,k;
    cin >> n >> k;
    pq_ pq;
    // queue<int> ans;
    for(int i=0;i<n;i++){
        int tmp;
        cin >> tmp;
        cin.tie(0);
        if(k==0){cout << "NA\n";continue;}
        pq.push(tmp);
        
        if((int)pq.size()==k+1)pq.pop();
        if((int)pq.size()==k){
            // ans.push(pq.top());
            cout << pq.top() << "\n";
            
        }else {
            cout << "NA\n";
        }
    }


    return 0;
}