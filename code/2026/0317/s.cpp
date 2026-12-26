void preLog()
{
    logn[1] = 0;
    logn[2] = 1;
    for(int i = 3; i < MAX; i++) logn[i] = logn[i / 2] + 1; 
}

int main()
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int n, m;
    cin >> n >> m;

void init()
{
    // 长度为 1 的区间最大值就是元素本身
    for(int i = 1; i <= n; i++) st[i][0] = a[i];

    for(int j = 1; (1 << j) <= n; j++)
        for(int i = 1; i + (1 << j) - 1 <= n; i++)
            st[i][j] = max(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
}


    for(int i=1; i<=m; i++)
    {
int query(int l, int r)
{
    int s = log[r - l + 1];
    return max(st[l][s], st[r - (1 << s) + 1][s]);
}
int s = log2(r - l + 1);
cout << max(st[l][s] ,st[r - (1 << s) + 1][s]) << endl;
    }
    return 0;
}