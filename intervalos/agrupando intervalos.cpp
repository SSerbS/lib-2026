void solve()
{
    ll n;cin>>n;
    string s;cin>>s;
    vector<array<ll,2>> vec;
    ll l = 0, r = n-1;
    while(l<=r){ //criando intervalo pra essa questão, adaptar
        if(s[l]!=s[r]){
            if(s[l]>s[r]){
                vec.push_back({s[r],s[l]});
            } else{
                vec.push_back({s[l],s[r]});
            }
        }
        l++;r--;
    }
    sort(all(vec));
    vector<array<ll,2>> groups;
    for(auto& [u,v] : vec){
        if(groups.empty() || groups.back()[1] < u){
            groups.push_back({u,v});
        } else{
            groups.back()[1] = max(groups.back()[1], v);
        }
    }
    ll ops{0};
    for(auto& [u,v] : groups){
        ops += v-u;
    }
    cout<<ops;
}
