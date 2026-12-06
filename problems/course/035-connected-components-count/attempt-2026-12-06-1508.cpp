#include <iostream>
#include <vector>


using namespace std;
int findroot(vector<int> &a,const int &x){
    if(a[x]==x)return x;
    else {
        int tmp=findroot(a,a[x]);
        a[x]=tmp;
        return tmp;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    vector<int> a(n+1,1),sz(n+1,1),ans;
    for(int i=1;i<=n;i++)a[i]=i;
    for(int i=0,comp=n;i<m;i++){
        char input;
        cin >> input;
        int x,y,ra,rb;
        switch(input){
            case 'C':
                ans.push_back(comp);
                break;
            case 'U':
                cin >> x >> y;
                ra=findroot(a,x);
                rb=findroot(a,y);
                if(ra!=rb){
                    comp--;
                    if(sz[ra]>sz[rb]){
                        a[rb]=ra;
                        sz[ra]+=sz[rb];
                    }else {
                        a[ra]=rb;
                        sz[rb]+=sz[ra];
                    }
                }
                break;
            case 'S':
                cin >> x;
                ans.push_back(sz[findroot(a,x)]);
                break;
        }
    }
    // cout << ans.size() << "\n";
    for(int i=0;i<(int)ans.size();i++){
        cout << ans[i] << "\n";
    }


    return 0;
}

/*
1 3
C S 1 C->1 1 1
3 7
U 1 1 S 1 C U 2 1 U 3 2 C S 1-> 1 3 1 3
4 4
U 1 2 U 1 3 U 2 4 S 3->4
1 0 ->(EOF)
*/