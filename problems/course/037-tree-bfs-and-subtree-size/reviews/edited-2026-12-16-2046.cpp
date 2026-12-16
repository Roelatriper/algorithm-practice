#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;
int n,r;
void deepseek(vector<vector<int> > &a,vector<int> &sub,int r,int pr){
    for(int i=0;i<(int)a[r].size();i++){
        if(a[r][i]==pr){
            continue;
        }else {
            deepseek(a,sub,a[r][i],r);
            sub[r]+=sub[a[r][i]];
        }
    }
    return ;
}

void broadseek(vector<vector<int> > &a,int r){
    queue<int> tmp,ans;
    tmp.push(r);
    ans.push(r);
    vector<bool> isvisited(n+1,0);
    isvisited[r]=1;
    while(!tmp.empty()){
        int p=tmp.front();
        tmp.pop();
        for(int i=0;i<(int)a[p].size();i++){
            if(isvisited[a[p][i]]==1)continue;
            else {
                tmp.push(a[p][i]);
                ans.push(a[p][i]);
                isvisited[a[p][i]]=1;
            }
        }
    }
    int ttmp=(int)ans.size();
    for(int i=0;i<ttmp-1;i++){
        cout << ans.front() << " ";
        ans.pop();
    }cout << ans.front() << "\n";
    ans.pop();
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> r;
    vector<vector<int> > a(n+1);
    vector<int> sub(n+1,1);
    for(int i=0;i<n-1;i++){
        int u,v;
        cin >> u >> v;
        a[u].push_back(v);
        a[v].push_back(u);
    }
    for(int i=0;i<n;i++){
        sort(a[i+1].begin(),a[i+1].end());
    }
    broadseek(a,r);
    deepseek(a,sub,r,0);
    for(int i=1;i<n;i++){
        cout << sub[i] << " ";
    }cout << sub[n] << "\n";

    return 0;
}

/*
1 1
->1\n1

4 3
4 3
2 3
1 3
->
3 1 2 4
1 1 1 4

5 4
4 5
4 3
3 1
1 2
->
4 3 5 1 2
2 1 3 5 1


*/