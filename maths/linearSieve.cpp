#include <bits/stdc++.h>
using namespace std;

#define int long long
typedef pair<int,int> pii;

const int MOD = 998244353;

const int N = 1e7+1;
vector<int> lpf(N), phi(N), mu(N), pri;

vector<pii> fact(int x){
    vector<pii> res;
    while(x > 1){
        int p = lpf[x], cn = 0;
        while(x % p == 0) x /= p, cn++;
        res.push_back({p,cn});
    }
    return res;
}

void sieve(){
    iota(lpf.begin(), lpf.end(), 0);
    phi[1] = mu[1] = 1;

    for(int x = 2; x < N; x++){
        if(lpf[x] == x){
            pri.push_back(x);
            phi[x] = x-1;
            mu[x] = -1;
        }

        for(auto p : pri){
            if(p*x >= N || p > lpf[x]) break;
            lpf[p*x] = p;

            if(p == lpf[x]){
                phi[p*x] = phi[x] * p;
                mu[p*x] = 0;
            }else{
                phi[p*x] = phi[x] * (p-1);
                mu[p*x] = -mu[x];
            }
        }
    }
}

int32_t main(){
    ios::sync_with_stdio(0);
    cin.tie(0);

    sieve();
}
