#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define endl '\n'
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
    int n, q; cin >> n >> q;
    vector<int> a(n);
    vector<int> p(n+1, 1);
    for (auto& x : a) cin >> x;
    for (int i = 2; i <= n; ++i) {
        if (!p[i]) continue;
        for (int j = i * i; j <= n; j += i) p[j] = 0;
    }
    vector<int> divs;
    for (int i = 1; i * i <= n; ++i) {
        if (n % i) continue;
        if (p[n/i]) divs.pb(i);
        if (i*i != n and p[i]) divs.pb(n/i);
    }
    sort(all(divs));
    divs.pop_back();
    vector<vector<int>> score;
    int ans = 0;
    set<ii> sexo;
    for (auto d : divs) {
        score.pb(vector<int>(d, 0));
        for (int i = 0; i < n; ++i) score.back()[i%d] += a[i];
    }
    for (int i = 0; i < sz(divs); ++i) {
        for (int j = 0; j < divs[i]; ++j) sexo.insert({-score[i][j]*divs[i], n*i+j});
        ckmax(ans, divs[i] * (*max_element(all(score[i]))));
    }
    cout << ans << endl;
    while (q--) {
        int p, x; cin >> p >> x; --p;
        ans = 0;
        for (int i = 0; i < sz(divs); ++i) {
            int d = divs[i];
            sexo.erase({-score[i][p%d]*d, i*n + (p%d)});
            score[i][p%d] += (x - a[p]);
            sexo.insert({-score[i][p%d]*d, i*n + (p%d)});
        }
        auto [aa, bb] = *begin(sexo);
        cout << -aa << endl;
        a[p] = x;
    }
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
