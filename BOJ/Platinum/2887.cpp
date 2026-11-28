#include <bits/stdc++.h>
#define ll long long int
#define INF 1e13
#define pii pair<int, int>
#define priqueue priority_queue<pii,vector<pii>,greater<pii>>
using namespace std;

//BOJ 2887: 행성 터널
//난이도: 플레5

struct dat{int a,b,d;};
bool sortD(const dat &d1, const dat &d2) {return d1.d < d2.d;}

const int mx = 100001;
int N, ans=0, parent[mx];
vector<pii> Vx, Vy, Vz;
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
    cin >> N;
    Vx.resize(N); Vy.resize(N); Vz.resize(N);
    for(int i=0;i<N;i++) {
        cin >> Vx[i].first >> Vy[i].first >> Vz[i].first;
        Vx[i].second = Vy[i].second = Vz[i].second = i;
    }
    sort(Vx.begin(),Vx.end());
    sort(Vy.begin(),Vy.end());
    sort(Vz.begin(),Vz.end());
    for(int i=1;i<N;i++) {
        G.push_back({Vx[i-1].second,Vx[i].second,Vx[i].first-Vx[i-1].first});
        G.push_back({Vy[i-1].second,Vy[i].second,Vy[i].first-Vy[i-1].first});
        G.push_back({Vz[i-1].second,Vz[i].second,Vz[i].first-Vz[i-1].first});
    }
    sort(G.begin(),G.end(),sortD);
    int diversity=N;
    for(int i=0;i<N;i++) parent[i]=i;
    int j=0;
    while(j<3*N-3 && diversity>1) {
        if(!sameParent(G[j].a,G[j].b)) {
            diversity --;
            ans += G[j].d;
            unite(G[j].a,G[j].b);
        }
        j++;
    }
    cout << ans << '\n';
    return 0;
}
