// 代码未处理距离两个系统距离相同的情况，导致错误。可用排序进行修改，zifu现在好累累，如果之后强强zifu来补题看到这个注释记得改改啦
// 喜欢zifu喵 —— 08-23-2025 13:19

#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
    int max1=0, max2=0;
    int x1, y1, x2, y2;
    cin >> x1 >> y1 >> x2 >> y2;
    int n; cin >> n;
    for(int i=1; i<=n; i++)
    {
        int x, y; cin >> x >> y;
        if((x-x1)*(x-x1) + (y-y1)*(y-y1) >= (x-x2)*(x-x2) + (y-y2)*(y-y2))
            max2 = max(max2, (x-x2)*(x-x2) + (y-y2)*(y-y2));
        else max1 = max(max1, (x-x1)*(x-x1) + (y-y1)*(y-y1));
    }
    cout << max1 + max2;
    return 0;
}
