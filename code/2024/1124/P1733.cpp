
#include<bits/stdc++.h>
using namespace std;

int main()
{
    int l=1, r = 1e9;
    for(int i=1; i<=50; i++)
    {
        int mid = (l+r)/2;
        cout << mid << endl;
        int a;
        cin >> a;
        if(a == 1) r = mid-1;
        else if(a == -1) l = mid+1;
        else break;
    }
    return 0;
}
