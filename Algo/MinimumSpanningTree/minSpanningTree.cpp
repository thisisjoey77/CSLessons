
#include <bits/stdc++.h>
#define ll long long int
#define pii pair<int, int>
using namespace std;

//MST Template
//Joy Kim

struct dat{int a,b,d;};
bool sortD(const dat &d1, const dat &d2) {return d1.d < d2.d;}

const int mx = 100001;
int N, M, parent[mx];
ll ans=0;
vector<dat> G;

int find(int i) {
    if(i==parent[i]) return i;
    return parent[i] = find(parent[i]);
}

void unite(int u, int v) {
    u = find(u), v = find(v);
    parent[v] = u;
    return;
}

bool sameParent(int i1, int i2) {
    return find(i1)==find(i2);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> N >> M;

    for(int i=0;i<M;i++) {
        int a,b,d;
        cin >> a >> b >> d;
        G.push_back({a,b,d});
    }

    sort(G.begin(),G.end(),sortD);

    for(int i=1;i<=N;i++) parent[i]=i;

    int diversity=N;
    int j=0;

    while(j<M && diversity>1) {
        if(!sameParent(G[j].a,G[j].b)) {
            diversity--;
            ans += G[j].d;
            unite(G[j].a,G[j].b);
        }
        j++;
    }
    cout << ans << '\n';
    return 0;
}