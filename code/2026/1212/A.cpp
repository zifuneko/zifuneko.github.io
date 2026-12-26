struct Dinic 
{
    int head[N],dis[N],cur[N],cnt = 1,next[M],limit[M],to[M];
    void add(int u,int v,int w) {
        next[++cnt] = head[u],head[u] = cnt,to[cnt] = v,limit[cnt] = w;
        next[++cnt] = head[v],head[v] = cnt,to[cnt] = u,limit[cnt] = 0;
    }
    int dfs(int u,int res,int t) {
        if(u == t) return res;
        int flow = 0;
        for(int i = cur[u];i > 0 && res > 0;i = next[i]) {
            cur[u] = i;
            int c = min(res,limit[i]),v = to[i];
            if(dis[u] + 1 == dis[v] && c > 0) {
                int w = dfs(v,c,t);
                flow += w,res -= w,limit[i] -= w,limit[i ^ 1] += w;
            }
        }

        if(flow == 0) dis[u] = -1;
        return flow;
    }
    int maxflow(int s,int t) {
        int flow = 0;
        while(true) {
            memcpy(cur,head,sizeof(head));
            memset(dis,-1,sizeof(dis));
            dis[s] = 0;

            queue<int> tmp;
            tmp.push(s);
            while(tmp.empty() == false) {
                int u = tmp.front();
                tmp.pop();

                for(int i = head[u];i > 0;i = next[i]) {
                    int v = to[i];
                    if(dis[v] == -1 && limit[i] > 0) dis[v] = dis[u] + 1,tmp.push(v);
                }
            }

            if(dis[t] == -1) return flow;
            else flow += dfs(s,1e18,t);
        }
    }
} sk;
