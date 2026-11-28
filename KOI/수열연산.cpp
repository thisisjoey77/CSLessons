#include <bits/stdc++.h>
#define ll long long int
#define INF 1e9
#define pii pair<ll, ll>
#define priqueue priority_queue<pii,vector<pii>,greater<pii>>
using namespace std;

const int mx = 3001;
int N, M;
vector<int> A;
int B[mx], inB[mx];
bool possible=true;
int moveCnt=0;
string moves;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    memset(inB,-1,sizeof(inB));
    cin >> N >> M;
    A.resize(N+1);
    for(int i=1;i<=N;i++) {
        cin >> A[i];
    }
    for(int i=1;i<=M;i++) {
        cin >> B[i];
        inB[B[i]] = i;
    }
    for(int i=1;i<=M;i++) {
        int target = B[i], j=1;
        while(A[j]!=target) j ++;
        while(j+1<A.size() && inB[A[j+1]]<inB[A[j]]) {
            if(A[j+1]<A[j]) break;
            moveCnt ++;
            if(inB[A[j+1]]!=-1) {
                moves += "1 " + to_string(j) + "\n";
                swap(A[j],A[j+1]);
                j ++;
            }
            else {
                moves += "2 " + to_string(j) + "\n";
                A.erase(A.begin()+j+1);
            }
        }
        while(j-1>0) {
            if(inB[A[j-1]]!=-1) {
                if(inB[A[j-1]]<inB[A[j]] || A[j-1]>A[j]) break;
                moves += "1 " + to_string(j-1) + "\n";
                swap(A[j-1],A[j]);
            }
            else {
                if(A[j-1]<A[j]) {
                    moves += "1 " + to_string(j-1) + "\n";
                    swap(A[j-1],A[j]);
                }
                else {
                    moves += "2 " + to_string(j-1) + "\n";
                    A.erase(A.begin()+j-1);
                }
            }
            moveCnt ++; j--;
        }
    }
    if(A.size()-1!=M) possible = false;
    for(int i=1;i<=M;i++) {
        if(A[i]!=B[i]) possible = false;
    }
    if(!possible) cout << "NO\n";
    else cout << "YES\n" << moveCnt << '\n' << moves;
    return 0;
}
