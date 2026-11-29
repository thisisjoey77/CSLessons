#include <bits/stdc++.h>
#define ll long long int
#define INF 1e13
#define pii pair<ll, ll>
#define priqueue priority_queue<pii,vector<pii>,greater<pii>>
using namespace std;

//BOJ 2150: Strongly Connected Components
//난이도: 플레5

const int mx = 10001;
int V, E, cnt=0, id[mx], low[mx];
bool finished[mx];
stack<int> S;
vector<int> G[mx];
vector<vector<int>> SCC;

void dfs(int u) {
    id[u] = low[u] = ++cnt;
    S.push(u);
    for(int v : G[u]) {
        if(!id[v]) {
            dfs(v);
            low[u] = min(low[u],low[v]);
        }
        else if(!finished[v]) {
            low[u] = min(low[u],id[v]);
        }
    }
    if(id[u]==low[u]) {
        vector<int> comp;
        while(1) {
            int v = S.top(); S.pop();
            finished[v] = true;
            comp.push_back(v);
            if(v==u) break;
        }
        SCC.push_back(comp);
    }
    return;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    cin >> V >> E;
    int a, b;
    for(int i=0;i<E;i++) {
        cin >> a >> b;
        G[a].push_back(b);
    }
    for(int i=1;i<=V;i++) {
        if(!id[i]) dfs(i);
    }
    for(vector<int> &sc : SCC) sort(sc.begin(),sc.end());
    sort(SCC.begin(),SCC.end());
    int sz = SCC.size();
    cout << sz << '\n';
    for(vector<int> &sc : SCC) {
        for(int v : sc) cout << v << ' ';
        cout << "-1\n";
    }
    return 0;
}