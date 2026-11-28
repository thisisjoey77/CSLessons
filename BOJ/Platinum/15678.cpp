#include <bits/stdc++.h>
#define ll long long int
#define INF 1e16
#define pii pair<ll, ll>
#define priqueue priority_queue<pii,vector<pii>,greater<pii>>
using namespace std;

//BOJ 15678: 연세워터파크
//난이도: 플레5

const int mx = 100001;
int N, D;
ll segTree[mx<<2], A[mx];
ll ans=-INF;

ll search(int start, int end, int node, int lBound, int rBound) {
    if(rBound<start || end<lBound) return -INF;
    if(lBound<=start && end<=rBound) return segTree[node];
    int mid = (start+end) >> 1;
    ll lower = search(start,mid,node<<1,lBound,rBound);
    ll upper = search(mid+1,end,node<<1|1,lBound,rBound);
    return max(lower,upper);
}

void update(int start, int end, int node, int idx, ll val) {
    if(idx<start || end<idx) return;
    if(start==end) {
        segTree[node] = val;
        return;
    }
    int mid = (start+end) >> 1;
    update(start,mid,node<<1,idx,val);
    update(mid+1,end,node<<1|1,idx,val);
    segTree[node] = max(segTree[node<<1], segTree[node<<1|1]);
    return;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    for(int i=0;i<(mx<<2);i++) segTree[i] = -INF;
    cin >> N >> D;
    for(int i=1;i<=N;i++) {
        cin >> A[i];
    }
    update(1,N,1,1,A[1]); ans=max(ans,A[1]);
    for(int i=2;i<=N;i++) {
        int lB = max(1,i-D);
        ll pM = search(1,N,1,lB,i-1);
        ll d = max(pM+A[i],A[i]);
        update(1,N,1,i,d); ans = max(ans,d);
    }
    cout << ans << '\n';
    return 0;
}
