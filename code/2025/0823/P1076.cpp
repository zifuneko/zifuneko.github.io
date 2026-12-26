
#include<bits/stdc++.h>
using namespace std;
const int MOD = 20123;
struct Node{int open, num;} house[(int)1e5+5][105];
int have_door[(int)1e5+5];

int main()
{
    int N, M;
    cin >> N >> M;

    for(int i=1; i<=N; i++)
    {
        int door = 0;
        for(int j=0; j<M; j++)
        {
            cin >> house[i][j].open >> house[i][j].num;
            if(house[i][j].open == 1) door++;
        }
        have_door[i] = door;
    }

    int first, ans=0; cin >> first;
    for(int i=1; i<=N; i++)
    {
        ans += house[i][first].num; ans %= MOD;
        int steps = house[i][first].num % have_door[i];
        if(steps == 0) {steps = have_door[i];}

        int found = 0;
        int start = first;
        while(true)
        {
            if(house[i][start].open == 1)
            {
                found++;
                if(found == steps) {first = start; break;}
            }
            start = (start + 1) % M;
        }
    }
    cout << ans;

    return 0;
}
