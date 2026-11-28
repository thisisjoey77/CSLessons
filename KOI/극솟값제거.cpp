#include <bits/stdc++.h>
#define ll long long int
#define INF 1e13
#define pii pair<int, int>
using namespace std;

struct C {
    int l, r, t, idx;
    char type;
};

const int mx = 200001;
int N, Q;
int fenwick[mx], A[mx], ans[mx];
vector<C> V;

bool sortOff(const C &p1, const C &p2) {
    if (p1.t != p2.t) return p1.t < p2.t;
    return p1.type < p2.type; 
}

bool sortL(const C &p1, const C &p2) {
    return p1.l > p2.l;
}

void setEndpoints() {
    vector<pii> S;
    for(int i=1;i<=N;i++) {
        int maxDist = 0;
        while(!S.empty() && A[S.back().first]<A[i]) {
            if(S.size()>1) {
                int curDist = max(maxDist,S.back().second)+1;
                V.push_back({
                    S[S.size()-2].first, i,
                    curDist,
                    -1, 'E'
                });
                maxDist = max(maxDist,curDist);
            }
            S.pop_back();
        }
        S.push_back(make_pair(i, maxDist));
    }
}

int search(int idx) {
    int val = 0;
    while(idx>0) {
        val += fenwick[idx];
        idx -= (idx & -idx);
    }
    return val;
}

void update(int idx, int val) {
    while(idx<=N) {
        fenwick[idx] += val;
        idx += (idx & -idx);
    }
}

void cdq(int start, int end) {
    if(start>=end) return;

    int mid = (start+end) >> 1;

    cdq(start, mid); cdq(mid+1, end);

    vector<C> leftE, rightQ;
    for(int i=start;i<=mid;i++) {
        if(V[i].type == 'E') leftE.push_back(V[i]);
    }
    for(int i=mid+1;i<=end;i++) {
        if(V[i].type == 'Q') rightQ.push_back(V[i]);
    }

    sort(leftE.begin(), leftE.end(), sortL);
    sort(rightQ.begin(), rightQ.end(), sortL);

    int lSz = leftE.size(), rSz = rightQ.size();
    int j = 0;
    queue<int> changed;

    for(int i=0;i<rSz;i++) {
        while(j<lSz && leftE[j].l >= rightQ[i].l) {
            update(leftE[j].r,1);
            changed.push(leftE[j].r);
            j++;
        }
        ans[rightQ[i].idx] -= search(rightQ[i].r);
    }
    
    while(changed.size()) {
        update(changed.front(),-1);
        changed.pop();
    }
    return;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    cin >> N >> Q;
    for(int i=1;i<=N;i++) cin >> A[i];

    for(int i=0;i<Q;i++) {
        C q;
        cin >> q.l >> q.r >> q.t;
        q.idx = i, q.type = 'Q';
        ans[i] = q.r-q.l+1;
        V.push_back(q);
    }

    setEndpoints();
    sort(V.begin(), V.end(), sortOff);
    cdq(0, V.size()-1);

    for(int i=0;i<Q;i++) {
        cout << ans[i] << '\n'; 
    }
    return 0;
}
