#include <iostream>
#include <vector>
#include <queue>

using namespace std;
int find_root(int x,vector<int> &a){
    if(a[x]==x)return x;
    else {
        int tmp=find_root(a[x],a);
        a[x]=tmp;
        return tmp;
    }
}


int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    vector<int> a(n+1),sz(n+1,1);
    vector<bool> ans;
    for(int i=0;i<n;i++){
        a[i+1]=i+1;
    }
    for(int i=0;i<m;i++){
        char char_;
        cin >> char_;
        int tmp_1,tmp_2;
        cin >> tmp_1 >> tmp_2;
        int ra=find_root(tmp_1,a),rb=find_root(tmp_2,a);
        if(char_=='U'){
            if(ra!=rb){
                if(sz[ra]<sz[rb]){
                    sz[rb]+=sz[ra];
                    a[ra]=rb;
                }else {
                    sz[ra]+=sz[rb];
                    a[rb]=ra;
                }
            }
        }else {
            if(ra==rb)ans.push_back(1);
            else ans.push_back(0);
        }
    }
    for(int i=0;i<(int)ans.size();i++){
        if(ans[i]==1)cout << "YES\n";
        else cout << "NO\n";
    }



    return 0;
}