void dijkstra() {
  memset(dis, 0x3f, sizeof dis);
  dis[s][0] = 0;  // 起点，未使用免费权
  pq.push(State(s, 0, 0));
  
  while (!pq.empty()) {
    const State top = pq.top(); pq.pop();
    int u = top.v, nowCnt = top.cnt;
    
    if (done[u][nowCnt]) continue;
    done[u][nowCnt] = true;
    
    for (遍历u的所有邻边) {
      int v = 邻接顶点, w = 边权重;
      
      // 情况1: 使用免费通行权 (如果还有剩余)
      if (nowCnt < k && dis[v][nowCnt + 1] > dis[u][nowCnt]) {
        dis[v][nowCnt + 1] = dis[u][nowCnt];  // 距离不变，免费次数+1
        pq.push(State(v, dis[v][nowCnt + 1], nowCnt + 1));
      }
      
      // 情况2: 正常支付费用
      if (dis[v][nowCnt] > dis[u][nowCnt] + w) {
        dis[v][nowCnt] = dis[u][nowCnt] + w;  // 距离增加，免费次数不变
        pq.push(State(v, dis[v][nowCnt], nowCnt));
      }
    }
  }
}
