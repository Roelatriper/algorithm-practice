#include <iostream>
#include <vector>
#include <algorithm>


using namespace std;
void dfs(const vector<vector<int> > &a,vector<bool> &vis,vector<int> &comp,int i){
    vis[i]=1;
    comp.push_back(i);
    for(int j=0;j<(int)a[i].size();j++){
        if(!vis[a[i][j]]){
            dfs(a,vis,comp,a[i][j]);
        }
    }
}

void dfs(const vector<vector<int> > &a,vector<bool> &vis,int n){
    int cnt=0;
    vector<vector<int> > fin;
    for(int i=1;i<=n;i++){
        if(!vis[i]){
            fin.push_back(vector<int>());
            dfs(a,vis,fin.back(),i);
            sort(fin[cnt].begin(),fin[cnt].end());
            cnt++;
        }
    }
    cout << cnt << "\n";
    for(int i=0;i<cnt;i++){
        int j,temp=(int)fin[i].size();
        for(j=0;j<temp;j++){
            if(j<temp-1)cout << fin[i][j] << " ";
            if(j==temp-1)cout << fin[i][j] << "\n";
        }
    }
}



int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    vector<vector<int> > a(n+1);
    vector<bool> vis(n+1,0);
    for(int i=0;i<m;i++){
        int p,q;
        cin >> p >> q;
        a[p].push_back(q);
        a[q].push_back(p);
    }
    dfs(a,vis,n);


    return 0;
}