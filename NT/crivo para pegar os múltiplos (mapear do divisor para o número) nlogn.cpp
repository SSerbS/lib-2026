//podia ter usado um vb

    ll n; cin>>n;
    set<ll> vec; FOR(n){ll x;cin>>x;vec.emplace(x);}
    vvll divs(2e6);
    for(int i = 1; i < maxn; i++){
        for(int j = i; j <maxn; j+=i){
            if(vec.find(j)!=vec.end())divs[i].emplace_back(j);
        }
    }
    for(int i = 1e6+5; i>=0; i--){
        if(divs[i].size()>1){
            cout<<i; return;
        }
    }
