#include <bits/stdc++.h>
#define ll long long int
#define INF 1e13
#define pii pair<ll, ll>
#define priqueue priority_queue<pii,vector<pii>,greater<pii>>
using namespace std;

//BOJ 1086: 박성원
//난이도: 플레5

const int mx = 51, nMx=16, mMx=101, dMx=1<<nMx;
ll N, K, num, den, tK[mx], sM[mx], DP[dMx][mMx]={0,};
string T[nMx];

void init() {
    tK[0]=1;
    for(int i=1;i<mx;i++) {
        tK[i] = (tK[i-1]*10)%K;
    }
    return;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    cin >> N;
    for(int i=0;i<N;i++) {
        cin >> T[i];
    }
    cin >> K;
    init();
    for(int i=0;i<N;i++) {
        string t = T[i];
        ll r=0, sz = t.size();
        for(int j=0;j<sz;j++) {
            r = (r*10 + (t[j]-'0'))%K;
        }
        DP[1<<i][r] ++, sM[i] = r;
    }
    den=1; for(int i=1;i<=N;i++) den*=i;
    for(int i=1;i<(1<<N);i++) {
        for(int j=0;j<K;j++) {
            for(int k=0;k<N;k++) {
                if((1<<k) & i) continue;
                int nIdx = (1<<k) | i;
                ll nK = ((j*tK[T[k].size()])%K + sM[k])%K;
                DP[nIdx][nK] += DP[i][j];
            }
        }
    }
    num = DP[(1<<N)-1][0];
    ll D = gcd(num,den);
    if(!num) cout << "0/1\n";
    else cout << num/D << "/" << den/D << '\n';
    return 0;
}
