#include <bits/stdc++.h>
#define ll long long int
#define INF 1e9
#define pii pair<ll, ll>
#define priqueue priority_queue<pii,vector<pii>,greater<pii>>
using namespace std;

//BOJ 1854: K번째 최단경로 찾기
//난이도: 플레4

const int mx = 1001;
int N, M, K;
vector<pii> G[mx];
priority_queue<int> dist[mx];

void dijkstra() {
    priqueue pq;
    dist[1].push(0);
    pq.push(make_pair(0,1));
    while(!pq.empty()) {
        int d = pq.top().first, u=pq.top().second;
        pq.pop();
        if(dist[u].top()<d) continue;
        for(pii nxt : G[u]) {
            int v = nxt.first, dV = nxt.second;
            int nCost = d + dV;
            if(dist[v].size()==K && dist[v].top() <= nCost) continue;
            while(dist[v].size()>=K) dist[v].pop();
            dist[v].push(nCost);
            pq.push(make_pair(nCost,v));
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    cin >> N >> M >> K;
    int a, b, c;
    for(int i=0;i<M;i++) {
        cin >> a >> b >> c;
        G[a].push_back(make_pair(b,c));
    }
    dijkstra();
    for(int i=1;i<=N;i++) {
        if(dist[i].size()<K) cout << "-1\n";
        else cout << dist[i].top() << '\n';
    }
    return 0;
}