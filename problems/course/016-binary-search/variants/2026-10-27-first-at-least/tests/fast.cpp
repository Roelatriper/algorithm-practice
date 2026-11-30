#include <iostream>
#include <vector>
// #include <cstdlib>
// #include <ctime>

using namespace std;

int main(){
    int n,t;
    cin >> n >> t;
    vector<int> a(n),q(t),ans(t);
    for(int i=0;i<n;i++)cin >> a[i];
    for(int i=0;i<t;i++){
        cin >> q[i];
        int left=0,right=n-1,mid;
        ans[i]=-1;
        while(left<=right){
            mid=(left+right)/2;
            if(a[mid]>=q[i]){
                ans[i]=mid+1;
                right=mid-1;
            }else {
                if(a[mid]<q[i]){
                    left=mid+1;
                }
            }
        }
    }
    // srand((unsigned)time(nullptr));
    for(int i=0;i<t;i++){
        // if(rand()%5==0)ans[i]+=1;
        cout << ans[i] << endl;
    }


    return 0;
}