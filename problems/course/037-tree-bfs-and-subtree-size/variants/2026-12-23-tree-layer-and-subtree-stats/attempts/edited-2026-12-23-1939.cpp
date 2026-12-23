#include <iostream>
#include <vector>
// #include <algorithm>
#include <queue>
#define ll long long

using namespace std;

void bfs(vector<vector<int> > &a,int r,vector<int> &depth){
    queue<int> tmp;
    tmp.push(r);
    depth[r]=0;
    // vector<bool> is_visited(n+1,0); 
    while(!tmp.empty()){
        int np=tmp.front();
        tmp.pop();
        for(int i=0;i<(int)a[np].size();i++){
            if(depth[a[np][i]]==-1){
                depth[a[np][i]]=depth[np]+1;
                tmp.push(a[np][i]);
            }else continue;
        }
    }
    return ;
}

void dfs(vector<vector<int> > &a,vector<ll int> &sub_sum
    ,vector<int> &leaf_cnt,int v,int p){
    bool is_child=0;
    for(int i=0;i<(int)a[v].size();i++){
        
        if(a[v][i]==p)continue;
        else {
            is_child=1;
            dfs(a,sub_sum,leaf_cnt,a[v][i],v);
            sub_sum[v]+=sub_sum[a[v][i]];
            leaf_cnt[v]+=leaf_cnt[a[v][i]];
        }
    }
    if(!is_child)leaf_cnt[v]=1;
    return ;
}

int main(){
    cin.tie(0);
    ios::sync_with_stdio(0);
    int n,r,k;
    cin >> n >> r >> k;
    vector<ll int> sub_sum(n+1);
    for(int i=1;i<=n;i++){
        cin >> sub_sum[i];
    }
    vector<vector<int> > a(n+1);
    for(int i=0;i<n-1;i++){
        int u,v;
        cin >> u >> v;
        a[u].push_back(v);
        a[v].push_back(u);
    }
    
    vector<int>leaf_cnt(n+1,0),depth(n+1,-1);
    bfs(a,r,depth);
    queue<int> ans_1;
    for(int i=1;i<=n;i++){
        if(depth[i]==k){
            ans_1.push(i);
        }
    }
    if(ans_1.empty()){cout << "NONE\n";}
    else while(!ans_1.empty()){
        // cout << "loop\n";
        if(ans_1.size()!=1)cout << ans_1.front() << " ";
        else cout << ans_1.front() << "\n";
        ans_1.pop();
    }
    dfs(a,sub_sum,leaf_cnt,r,0);
    for(int i=1;i<n;i++){
        cout << sub_sum[i] << " ";
    }cout << sub_sum[n] << endl;
    for(int i=1;i<n;i++){
        cout << leaf_cnt[i] << " ";
    }cout << leaf_cnt[n] << "\n";


    return 0;
}