#include <bits/stdc++.h>
#define ll long long int
#define INF 1e13
#define ADD 100000
#define pii pair<ll, ll>
#define priqueue priority_queue<pii,vector<pii>,greater<pii>>
using namespace std;

//BOJ 11280: 2-SAT Problem
//난이도: 플레4

const int mx = 20002;
int N, M, cnt=0, ans=1, id[mx], low[mx], sIdx[mx];
bool finished[mx];
unordered_map<int,int> um;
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
        else if(!finished[v]) low[u] = min(low[u],id[v]);
    }
    if(id[u]==low[u]) {
        vector<int> comp;
        while(1) {
            int cur = S.top(); S.pop();
            comp.push_back(cur);
            finished[cur] = true;
            if(cur==u) break;
        }
        SCC.push_back(comp);
    }
    return;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    cin >> N >> M;
    for(int i=-N,j=0;i<=N;i++,j++) {
        um[i] = j;
    }
    int a, b;
    for(int i=0;i<M;i++) {
        cin >> a >> b;
        G[um[-a]].push_back(um[b]);
        G[um[-b]].push_back(um[a]);
    }
    for(int i=-N;i<=N;i++) {
        if(!id[um[i]]) dfs(um[i]);
    }
    int sz = SCC.size();
    for(int i=0;i<sz;i++) {
        for(int v : SCC[i]) {
            sIdx[v] = i;
        }
    }
    for(int i=1;i<=N;i++) {
        if(sIdx[um[i]] == sIdx[um[-i]]) ans = 0;
    }
    cout << ans << '\n';
    return 0;
}