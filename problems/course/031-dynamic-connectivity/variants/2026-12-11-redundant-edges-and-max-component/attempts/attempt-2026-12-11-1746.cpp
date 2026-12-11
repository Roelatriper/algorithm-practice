#include <iostream>
#include <vector>
// #include <queue>

using namespace std;
int findrt(vector<int> &parent,int x/*,int status*/){
    if(parent[x]==x)return x;
    else {
        int tmp;
        // cout << (status==1?"left ":"right ") << x << ":" << parent[x] << "\n";
        tmp=findrt(parent,parent[x]);
        parent[x]=tmp;
        return tmp;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    int max_sz=1,redundant=0,components=n;
    vector<int> parent(n+1),sz(n+1,1);
    if(m==0){
        return 0;
    }
    for(int i=1;i<n+1;i++){
        parent[i]=i;
    }
    for(int i=0;i<m;i++){
        int tmp_1,tmp_2;
        cin >> tmp_1 >> tmp_2;
        int ra=findrt(parent,tmp_1),rb=findrt(parent,tmp_2);
        if(ra==rb){redundant++;}
        else {
            components--;
            int bigger_x=sz[ra]>sz[rb]?ra:rb,smaller_x=sz[ra]>sz[rb]?rb:ra;
            parent[smaller_x]=bigger_x;
            sz[bigger_x]+=sz[smaller_x];
            max_sz=max_sz>sz[bigger_x]?max_sz:sz[bigger_x];
            // cout << i+1 << ":merge:" << bigger_x << "," << smaller_x <<"\n";
        }
        cout << components << " " << max_sz << " " << redundant << "\n";
    }


    return 0;
}