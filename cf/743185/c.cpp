#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
#define int ll

using namespace std;

using ll = long long;
using ull = unsigned long long;
using ii = pair<int,int>;
using iii = tuple<int,int,int>;

const int inf = 2e9+1;
const int mod = 1e9+7;
const int maxn = 3e5+100;

template<typename X, typename Y> bool ckmin(X& x, const Y& y) { return (y < x) ? (x=y,1):0; }
template<typename X, typename Y> bool ckmax(X& x, const Y& y) { return (x < y) ? (x=y,1):0; }

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int rnd(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}

void solve() {
    int q1 = 0;
    for (int i = 0; i < 30; i += 2) q1 += (1 << i);
    vector<int> qtd(32);
    cout << q1 << endl;
    int z1; cin >> z1;
    int last = 0;
    for (int i = 0; i <= 30; i += 2) {
        if (last and (z1 >> i & 1)) qtd[i-1] = 2;
        if (z1 >> (i+1) & 1) last = 1, qtd[i+1] = 0;
        else last = 0, qtd[i+1] = 1;
    }
    cout << (2*q1) << endl;
    int z2; cin >> z2;
    int m3 = z2 & 3;
    if (m3 == 0) qtd[0] = 0;
    if (m3 == 1) qtd[0] = 1;
    if (m3 == 2) qtd[0] = 2;
    for (int i = 2; i < 30; i += 2) { 
        if (z2 >> i & 1) {
            if (z2 >> (i+1) & 1) qtd[i] = 2;
            else qtd[i] = 0;
        } else qtd[i] = 1;
    }
    cout << "!" << endl;
    int x; cin >> x;
    int ans = 0;
    for (int i = 0; i < 30; ++i) {
        if (x >> i & 1) ans += (1LL << (i+1));
        else ans += (qtd[i] << i);
    }
    cout << ans << endl;
}

int32_t main() {_
#ifndef gato
    int t = 1; cin >> t;
    while(t--) solve();
#else
    int t = 1;
    while (true) {
        int my = solve(), ans = brute();
        if (my != ans) {
            cout << "Wrong answer on test " << t << endl;
            cout << "Solve: " << my << endl;
            cout << "Brute: " << ans << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
