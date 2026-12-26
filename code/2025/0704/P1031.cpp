
#include <bits/stdc++.h>
using namespace std;

int a[105];
int main()
{
    int N, sum=0;
    cin >> N;

    for(int i=1; i<=N; i++)
    {
        cin >> a[i];
        sum += a[i];
    }

    int cnt=0, average=sum/N;
    for(int i=1; i<=N; i++)
    {
        if(a[i] == average) continue;
        if(a[i] > average) a[i+1] += a[i]-average, cnt++;
        else a[i+1] -= average-a[i], cnt++;
    }
    cout << cnt;
    return 0;
}
