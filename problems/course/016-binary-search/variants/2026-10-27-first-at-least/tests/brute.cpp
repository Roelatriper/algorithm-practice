#include <iostream>
#include <vector>
using namespace std;

int main(){
    int n,t;
    cin >> n >> t;
    vector<int> a(n),q(t),ans(t);
    for(int i=0;i<n;i++){
        cin >> a[i];
    }
    for(int i=0;i<t;i++){
        cin >> q[i];
        for(int j=0;j<n;j++){
            if(a[j]>=q[i]){
                ans[i]=j+1;
                goto flag;
            }else {
                continue;
            }
        }ans[i]=-1;
        flag:
    ;}
    for(int i=0;i<t;i++){
        cout << ans[i] << endl;
    }


    return 0;
}