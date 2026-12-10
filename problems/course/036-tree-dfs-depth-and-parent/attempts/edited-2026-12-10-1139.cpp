#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
int dfs(int &u,int v,vector<vector<int> > &adj,vector<int> &fa,vector<int> &depth){
    // int depths=0;
    fa[u]=v;
    for(int i=0;i<(int)adj[u].size();i++){
        if(adj[u][i]==v)continue;
        else {
            depth[u]=dfs(adj[u][i],u,adj,fa,depth)+1;
            // depths=tmp>depths?tmp:depths
            depth[v]=(depth[u]>depth[v]-1?depth[u]:depth[v]-1)+1;
        }
    }
    // return depths;
    return 1;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,r;
    cin >> n >> r;
    vector<vector<int> > adj(n);
    vector<int> fa(n),depth(n,0);
    adj[r].push_back(0);
    for(int i=0;i<n-1;i++){
        int a,b;
        cin >> a >> b;  
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    int ans=dfs(r,0,adj,fa,depth);
    for(int i=0;i<n;i++){
        cout << fa[i] << " ";
    }cout << "\n";
    for(int i=0;i<n;i++){
        cout << depth[i] << " ";
    }cout << "\n";
    cout << ans << "\n";

    return 0;
}