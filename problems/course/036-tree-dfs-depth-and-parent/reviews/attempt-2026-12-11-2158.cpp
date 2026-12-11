#include <iostream>
#include <vector>
#include <queue>

using namespace std;
void deepseek(int pr,int r,vector<int> &depth,vector<vector<int> > &fa,vector<int> &ans){
    depth[r]=depth[pr]+1;
    ans[r]=pr;
    for(int i=0;i<(int)fa[r].size();i++){
        if(fa[r][i]==pr){
            continue;
        }else {
            deepseek(r,fa[r][i],depth,fa,ans);
        }
    }
    return ;
}

int main(){
    int n,r;
    cin >> n >> r;
    vector<vector<int> > fa(n+1);
    fa[r].push_back(0);
    vector<int> depth(n+1,0); 
    for(int i=0;i<n-1;i++){
        int u,v;
        cin >> u >> v;
        fa[u].push_back(v);
        fa[v].push_back(u);
    }
    vector<int> ans(n+1);
    deepseek(0,r,depth,fa,ans);
    int max_sz=0;
    for(int i=1;i<=n;i++){
        cout << ans[i] << " ";
    }cout << "\n";
    for(int i=1;i<=n;i++){
        cout << --depth[i] << " ";
        if(max_sz<=depth[i])max_sz=depth[i];
    }cout << "\n";
    cout << max_sz << "\n";
    

    return 0;
}