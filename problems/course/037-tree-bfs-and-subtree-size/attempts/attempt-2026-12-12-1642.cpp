#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

void broadseek(const vector<vector<int> > &adj,queue<int> &seq,int n,int r){
    queue<int> handle;
    vector<bool> vi(n+1,0);
    handle.push(r);
    seq.push(r);
    vi[r]=1;
    while(!handle.empty()){
        int np = handle.front();
        handle.pop();
        for(int i=0;i<(int)adj[np].size();i++){
            if(vi[adj[np][i]]==1 || adj[np][i]==np){continue;}
            else {
                // cout << "marked." << "\n";
                vi[adj[np][i]]=1;
                handle.push(adj[np][i]);
                seq.push(adj[np][i]);    
            }
        }
    }
    return ;
}

void deepseek(vector<vector<int> > &adj,vector<int> &sub,int r,int pr){
    // int cnt=0;
    for(int i=0;i<(int)adj[r].size();i++){
        if(adj[r][i]==pr)continue;
        else {
            // cout << "NOT marked.\n";
            /*2:3 4 1  3:2*/
            // cout << "DEBUG: " << r << " " << i << "\n";
            sub[r]+=1;
            deepseek(adj,sub,adj[r][i],r);   
        }
    }
    // return cnt;
}



int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,r;
    cin >> n >> r;
    vector<vector<int> > adj(n+1);
    vector<int> sub(n+1,1);
    queue<int> seq;
    for(int i=0;i<n-1;i++){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    if(n==1){
        cout << r << '\n';
        cout << "1\n";
        return 0;
    }
    for(int i=0;i<n;i++){
        sort(adj[i].begin(),adj[i].end());
    }
    broadseek(adj,seq,n,r);
    deepseek(adj,sub,r,0);
    for(int i=0;i<n;i++){
        cout << seq.front() << " ";
        seq.pop();
    }cout << "\n";
    for(int i=1;i<=n;i++){
        cout << sub[i] << " ";
    }cout << "\n";

    return 0;
}