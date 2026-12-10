#include <iostream>
#include <vector>
// #include <algorithm>

using namespace std;
void dfs(int u,int v,vector<vector<int> > &adj,vector<int> &fa,vector<int> &depth){
    // int depths=0;
    fa[u]=v;
    for(int i=0;i<(int)adj[u].size();i++){
        int child=adj[u][i];
        if(child==v)continue;
        else {
            depth[child]=depth[u]+1;
            dfs(child,u,adj,fa,depth);
            // depths=tmp>depths?tmp:depths
            // depth[v]=(depth[u]>depth[v]-1?depth[u]:depth[v]-1)+1;
        }
    }
    // return depths;
    return ;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,r;
    cin >> n >> r;
    vector<vector<int> > adj(n+1);
    vector<int> fa(n+1),depth(n+1,0);
    for(int i=0;i<n-1;i++){
        int a,b;
        cin >> a >> b;  
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(r,0,adj,fa,depth);
    for(int i=1;i<=n;i++){
        cout << fa[i] << " ";
    }cout << "\n";
    for(int i=1;i<=n;i++){
        cout << depth[i] << " ";
    }cout << "\n";
    int ans=0;
    for(int i=1;i<=n;i++){
        ans=depth[i]>ans?depth[i]:ans;
    }cout << ans << "\n";
    

    return 0;
}


/*
1 1->1 0 \n0 \n0
3 2 2 3 1 2->2 0 2 \n1 0 1\n1
6 6 6 5 6 4 6 3 6 2 6 1->6 6 6 6 6 0\n1 1 1 1 1 0\n1
6 1 1 6 1 3 4 6 5 6 2 3->0 3 1 6 6 1 \n0 2 1 2 2 1 \n2

*/