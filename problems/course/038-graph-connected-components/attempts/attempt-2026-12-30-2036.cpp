#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>


using namespace std;
void dfs(vector<vector<int> > &a,vector<bool> &vis,vector<int> &comp,int i){
    vis[i]=1;
    comp.push_back(i);
    for(int j=0;j<(int)a[i].size();j++){
        if(!vis[a[i][j]]){
            dfs(a,vis,comp,a[i][j]);
        }
    }
}

void dfs(vector<vector<int> > &a,vector<bool> &vis,int n){
    int cnt=0;
    vector<vector<int> > fin;
    for(int i=1;i<=n;i++){
        if(!vis[i]){
            vector<int> comp;
            dfs(a,vis,comp,i);
            sort(comp.begin(),comp.end());
            fin.push_back(std::move(comp));
            cnt++;
        }
    }
    cout << cnt << "\n";
    for(int i=0;i<cnt;i++){
        int j;
        for(j=0;j<(int)fin[i].size();i++){
            cout << fin[i][j] << " ";
        }cout << "\n";
    }
}



int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    vector<vector<int> > a(m+1);
    vector<bool> vis(n+1,0);
    for(int i=0;i<n;i++){
        int p,q;
        cin >> p >> q;
        a[p].push_back(q);
        a[q].push_back(p);
    }
    dfs(a,vis,n);


    return 0;
}