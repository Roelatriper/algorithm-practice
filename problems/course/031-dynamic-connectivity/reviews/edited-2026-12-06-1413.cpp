#include <iostream>
#include <vector>
// #include <queue>

using namespace std;
int findroot(vector<int> &a,const int &x){
    if(a[x]==x)return x;
    else {
        int k=findroot(a,a[x]);
        a[x]=k;
        return k;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    vector<int> a(n+1),size_(n+1,1);
    vector<bool> ans;
    for(int i=1;i<=n;i++)a[i]=i;
    for(int i=0;i<m;i++){
        char input;
        cin >> input;
        int x,y;
        cin >> x >> y;
        if(input=='U'){
            
            int ra = findroot(a,x);
            int rb = findroot(a,y);
            // cout << ra << " " << rb << "\n";
            if(ra==rb)continue;
            else {
                if(size_[ra]>size_[rb]){
                    a[rb]=ra;
                    size_[ra]+=(size_[rb]);
                    // cout << size_[rb] << "\n";
                }else {
                    a[ra]=rb;
                    size_[rb]+=size_[ra];
                    // cout << size_[rb] << " else\n";
                }
            }
        }else if(input=='Q'){
            ans.push_back(findroot(a,x)==findroot(a,y)?1:0);
        }
    }
    for(int i=0;i<(int)ans.size();i++){
        cout << (ans[i]==1?"YES":"NO") << "\n";
    }


    return 0;
}

/*
3 4
U 1 2 U 1 3 Q 2 3 Q 1 3->YES YES
1 0
->
4 7
U 2 3 Q 3 4 Q 1 3 Q 1 3 Q 2 3 U 2 3 Q 2 3->NO NO NO YES YES

*/