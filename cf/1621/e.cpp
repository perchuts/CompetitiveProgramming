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
    int n, m; cin >> n >> m;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    sort(rbegin(a), rend(a));
    a.resize(m), reverse(all(a));
    vector<vector<int>> b(m), where(m);
    vector<int> sum(m), qtd(m);
    vector<array<int, 2>> ord;
    for (int i = 0; i < m; ++i) {
        cin >> qtd[i];
        b[i].resize(qtd[i]+1);
        where[i].resize(qtd[i]+1);
        for (int j = 0; j < qtd[i]; ++j) {
            cin >> b[i][j];
            sum[i] += b[i][j];
            ord.pb({i, j});
        }
        ord.pb({i, qtd[i]});
    }
    sort(all(ord), [&] (array<int, 2> x1, array<int, 2> x2) {
        int a1 = sum[x1[0]] - b[x1[0]][x1[1]], a2 = sum[x2[0]] - b[x2[0]][x2[1]];
        int v1 = a1 * (qtd[x2[0]]-(x2[1]!=qtd[x2[0]])), v2 = a2 * (qtd[x1[0]]-(x1[1]!=qtd[x1[0]]));
        if (v1 == v2) return x1 < x2;
        return v1 < v2;
    });
    vector<ii> z;
    vector<int> where2(m);
    for (int i = 0; i < sz(ord); ++i) {
        where[ord[i][0]][ord[i][1]] = i;
        if (ord[i][1] == qtd[ord[i][0]]) z.pb({i, ord[i][0]}), where2[ord[i][0]] = sz(z)-1;
    }
    vector<int> pr(m, 1), suf(m, 1), prox(m, m), ant(m, -1);
    for (int i = 0; i < m; ++i) {
        if (i != 0) {
            pr[i] = pr[i-1], ant[i] = ant[i-1];
            if (a[i-1] * qtd[z[i].second] < sum[z[i].second]) ant[i] = i;
        }
        pr[i] &= (a[i] * qtd[z[i].second] >= sum[z[i].second]);
    }
    for (int i = m-1; ~i; --i) {
        if (i != m-1) {
            suf[i] = suf[i+1], prox[i] = prox[i+1];
            if (a[i+1] * qtd[z[i].second] < sum[z[i].second]) prox[i] = i;
        }
        suf[i] &= (a[i] * qtd[z[i].second] >= sum[z[i].second]);
    }
    string ans;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < qtd[i]; ++j) {
            bool me = 1;
            if (where[i][j] < where[i][qtd[i]]) {
                int lx = lower_bound(all(z), pair(where[i][j], 0ll)) - begin(z);
                if (lx != 0) me &= pr[lx-1];
                int rx = where2[i];
                if (rx != m-1) me &= suf[rx+1];
                me &= (a[lx] * (qtd[i]-1) >= sum[i]-b[i][j]);
                me &= (prox[lx] >= rx);
            } else {
                int lx = where2[i];
                if (lx != 0) me &= pr[lx-1];
                int rx = lower_bound(all(z), pair(where[i][j], 0ll)) - begin(z) - 1;
                if (rx != m-1) me &= suf[rx+1];
                me &= (a[rx] * (qtd[i]-1) >= sum[i]-b[i][j]);
                me &= (ant[rx] <= lx);
            }
            ans += char('0' + me);
        }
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
