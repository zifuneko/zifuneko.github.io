void ST_init() {
    for(int i = 1; i <= n; i++) st[i][0] = i;

    for(int j = 1; (1 << j) <= n; j++)
        for(int i = 1; i + (1 << j) - 1 <= n; i++)
            st[i][j] = min(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
}

void preLog() { lb[1] = 0; lb[2] = 1; for(int i = 3; i < MAX; i++) lb[i] = lb[i / 2] + 1; }
int ST_query(int l, int r) {
    int s = lb[r - l + 1];
    return min(st[l][s], st[r - (1 << s) + 1][s]);
}