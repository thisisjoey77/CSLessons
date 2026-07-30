#include <bits/stdc++.h>
#define ll long long int
#define INF 1e13
#define pii pair<ll, ll>
#define priqueue priority_queue<pii,vector<pii>,greater<pii>>
using namespace std;

struct C{
    ll defSum, incSum;
    pii minVal;
};
//pii 최소값, 최소위치

struct dat{
    int idx, from, to;
};

const ll mx = 250001;
ll N, Q, A[mx];
vector<dat> V;
C segTree[mx<<2];
const C nullLeaf = {0,0,{INF,INF}};
ll lazy[mx<<2];
ll ans[mx];

C merging(const C &lower, const C &upper) {
    C ans;
    ans.defSum = lower.defSum + upper.defSum;
    ans.incSum = lower.incSum + upper.incSum;
    if(lower.minVal.first != upper.minVal.first) {
        ans.minVal = (lower.minVal.first<upper.minVal.first) ? lower.minVal : upper.minVal;
    }
    else {
        ans.minVal = (lower.minVal.second<upper.minVal.second) ? lower.minVal : upper.minVal;
    }
    return ans;
}

bool sorter(const dat &d1, const dat &d2) {
    return d1.from < d2.from;
}

void updateIndi(int start, int end, int node, int idx, pii val) {
    if(idx<start || end<idx) return;
    if(start==end) {
        segTree[node] = {val.first, val.second, make_pair(val.second,idx)};
        return;
    }
    int mid = (start+end) >> 1;
    updateIndi(start,mid,node<<1,idx,val);
    updateIndi(mid+1,end,node<<1|1,idx,val);
    segTree[node] = merging(segTree[node<<1], segTree[node<<1|1]);
    return;
}

void lazyUpdate(int start, int end, int node) {
    if(!lazy[node]) return;
    segTree[node].defSum -= lazy[node]*(end-start+1);
    segTree[node].minVal.first -= lazy[node];
    if(start!=end) {
        lazy[node<<1] += lazy[node];
        lazy[node<<1|1] += lazy[node];
    }
    lazy[node] = 0;
    return;
}

void updateRange(int start, int end, int node, int lBound, int rBound, ll val) {
    lazyUpdate(start,end,node);
    if(rBound<start || end<lBound) return;
    if(lBound<=start && end<=rBound) {
        lazy[node] += val;
        lazyUpdate(start,end,node);
        return;
    }
    int mid = (start+end) >> 1;
    updateRange(start,mid,node<<1,lBound,rBound,val);
    updateRange(mid+1,end,node<<1|1,lBound,rBound,val);
    segTree[node] = merging(segTree[node<<1], segTree[node<<1|1]);
    return;
}

C search(int start, int end, int node, int lBound, int rBound) {
    lazyUpdate(start,end,node);
    if(rBound<start || end<lBound) return nullLeaf;
    if(lBound<=start && end<=rBound) return segTree[node];
    int mid = (start+end) >> 1;
    C lower = search(start,mid,node<<1,lBound,rBound);
    C upper = search(mid+1,end,node<<1|1,lBound,rBound);
    return merging(lower, upper);
}

void init() {
    for(int i=0;i<(mx<<2);i++) {
        segTree[i] = nullLeaf;
        lazy[i] = 0;
    }
    return;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    init();
    cin >> N >> Q;
    for(int i=1;i<=N;i++) {
        cin >> A[i];
    }
    pii prev = make_pair(0,0), tmp;
    updateIndi(1,N,1,1,prev);
    for(int i=2;i<=N;i++) {
        if(A[i]<A[i-1]) {
            tmp = make_pair(ceil(log2((double)A[i-1]/A[i])),prev.first+prev.second);
        }
        else {
            tmp = make_pair(0,prev.first+prev.second-floor(log2((double)A[i]/A[i-1])));
            tmp.second = max(tmp.second,0LL);
        }
        updateIndi(1,N,1,i,tmp);
        prev = tmp;
    }
    V.resize(Q);
    for(int i=0;i<Q;i++) {
        cin >> V[i].from >> V[i].to;
        V[i].idx = i;
    }
    sort(V.begin(),V.end(),sorter);
    int leftEnd = 1, searchTo;
    C res;
    
    for(int i=0;i<Q;i++) {
        while(leftEnd<=V[i].from) {
            searchTo = N;
            res = search(1,N,1,leftEnd+1,searchTo);
            if(!res.minVal.first) {
                searchTo = res.minVal.second-1;
                res = search(1,N,1,leftEnd+1,searchTo);
            }
            while(searchTo>leftEnd) {
                updateRange(1,N,1,leftEnd+1,searchTo,res.minVal.first);
                searchTo = res.minVal.second-1;
                res = search(1,N,1,leftEnd+1,searchTo);
            }
            leftEnd ++;
        }
        res = search(1,N,1,V[i].from+1,V[i].to);
        ans[V[i].idx] = res.defSum + res.incSum;
    }
    for(int i=0;i<Q;i++) {
        cout << ans[i] << '\n';
    }
    return 0;
}

