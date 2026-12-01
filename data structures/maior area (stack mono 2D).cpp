ll stackmono(const vll& h){
    ll m=h.size();
    stack<int> st;
    ll maxa = 0;
    FOR(m+1){
        ll curh = (i==m) ? 0 : h[i];

        while(!st.empty() && h[st.top()] >= curh){
            ll hh = h[st.top()];
            st.pop();
            ll w = st.empty() ? i : i-st.top()-1;
            maxa = max(maxa, hh*w);
        }
        st.push(i);
    }
    return maxa;
}

void solve(){
    ll n,m;cin>>n>>m;
    vll h(m); ll ans=0;
    FOR(n){
        string s;cin>>s;
        FORj(m){
            if(s[j]=='.'){
                h[j]++;
            } else h[j]=0;
        }
        ans = max(ans,stackmono(h));
    }
    cout<<ans;
}
