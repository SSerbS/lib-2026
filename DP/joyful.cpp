#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using vll = vector<ll>;

#define FOR(n) for(int i = 0; i < n; i++)
#define FORj(n) for(int j = 0; j < n; j++)
#define FORk(n) for(int k = 0; k < n; k++)
#define all(x) x.begin(),x.end()

int di[4] = {0,-1,0,1}; //esq,cima,dir,baixo
int dj[4] = {-1,0,1,0};

const ll inf = 1e17;
const ll MAXN = 2e5;



void solve(){
    ll n;cin>>n;
    vll a(n),b(n),M(n),S(n);
    vll cand;
    FOR(n)cin>>a[i];
    FOR(n){
        cin>>b[i];
        M[i]=min(a[i],b[i]);
        S[i]=a[i]+b[i];
        cand.emplace_back(S[i]);
        cand.emplace_back(M[i]+1);
    }
    sort(all(M));
    sort(all(S));
    sort(all(cand));
    cand.erase(unique(all(cand)), cand.end());

    ll mincost{n};

    for(auto& c :cand){
        if(c<2)continue;
        ll cnts = upper_bound(all(S),c) - lower_bound(all(S),c);
        ll sufm = M.end() - lower_bound(all(M),c);
        ll cost = n-cnts+sufm;
        mincost = min(mincost,cost);
    }
    cout<<mincost;
}

int main(){
    cin.tie(NULL);
    ios::sync_with_stdio(0);
    int t = 1; //cin>>t;
    while(t--){
        solve();
        //cout<<'\n';
    }
}
