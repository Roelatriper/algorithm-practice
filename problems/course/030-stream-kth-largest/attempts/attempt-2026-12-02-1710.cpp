#include <iostream>
#include <vector>
#include <queue>

using namespace std;
typedef priority_queue<int,vector<int>,greater<int> > pq_;

int main(){
    int n,k;
    cin >> n >> k;
    priority_queue<int,vector<int>,greater<int> > pq;
    // queue<int> ans;
    for(int i=0;i<n;i++){
        int tmp;
        cin >> tmp;
        pq.push(tmp);
        if((int)pq.size()==k+1)pq.pop();
        if((int)pq.size()==k){
            // ans.push(pq.top());
            cout << pq.top() << endl;
            
        }else {
            cout << "NA" << endl;
        }
    }


    return 0;
}