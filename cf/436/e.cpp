#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define endl '\n'
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
#define int ll
//#define gato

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

mt19937 rng(69);

int rnd(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}

pair<int, vector<int>> solve(int n, int w, vector<int> a, vector<int> b) {
    vector<int> qtd(n);
    set<ii> l2, l1, w1;
    if (w & 1) {
        int opt = 0, id = -1;
        for (int i = 0; 2 * i < w; ++i) {
            qtd[i] = 2;
            if (ckmax(opt, b[i] - a[i])) id = i;
        }
        qtd[id]--;
    } else {
        for (int i = 0; 2 * i < w; ++i) qtd[i] = 2;
    }
    for (int i = 0; 2 * i < w; ++i) {
        if (qtd[i] == 2) l2.insert({b[i], i}), l1.insert({b[i]-a[i], i});
        else w1.insert({b[i]-a[i], i}), l1.insert({a[i], i});
    }
    // +1: -2, +1
    // +1: -1
    // +2: -1, -1
    // +2: -2
    auto add = [&] (int x) {
        int gain = (qtd[x] == 0 ? a[x] : b[x] - a[x]);
        if (w1.find({gain, x}) != end(w1)) w1.erase({gain, x});
        if (qtd[x]) l1.erase({a[x], x}), l2.insert({b[x], x});
        else w1.insert({b[x]-a[x], x});
        l1.insert({gain, x});
        qtd[x]++;
    };
    auto rem = [&] (int x) {
        int l = (qtd[x] == 2 ? b[x] - a[x] : a[x]);
        l1.erase({l, x});
        if (qtd[x] == 2) l2.erase({b[x], x}), l1.insert({a[x], x});
        else w1.erase({b[x] - a[x], x});
        w1.insert({l, x});
        qtd[x]--;
    };
    for (int i = (w+1)/2; i < n; ++i) {
        int opt = 0, tipo = 0;
        if (!l2.empty() and !w1.empty()) {
            int sc = (begin(w1)->first) - (prev(end(l2))->first) + a[i];
            if (ckmin(opt, sc)) tipo = 1;
        }
        if (!l1.empty()) {
            int sc = -(prev(end(l1))->first) + a[i];
            if (ckmin(opt, sc)) tipo = 2;
        }
        if (sz(l1) > 1) {
            int sc = -(prev(end(l1))->first) -(prev(prev(end(l1)))->first) + b[i];
            if (ckmin(opt, sc)) tipo = 3;
        }
        if (!l2.empty()) {
            int sc = -(prev(end(l2))->first) + b[i];
            if (ckmin(opt, sc)) tipo = 4;
        }
        if (tipo == 1) {
            int x = begin(w1)->second, y = prev(end(l2))->second;
            add(x), rem(y), rem(y), add(i);
        }
        if (tipo == 2) {
            int x = prev(end(l1))->second;
            rem(x), add(i);
        }
        if (tipo == 3) {
            int x = prev(end(l1))->second, y = prev(prev(end(l1)))->second;
            rem(x), rem(y), add(i), add(i);
        }
        if (tipo == 4) {
            int x = prev(end(l2))->second;
            rem(x), rem(x), add(i), add(i);
        }
		if (tipo == 0) w1.insert({a[i], i});
    }
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        if (qtd[i] == 1) ans += a[i];
        if (qtd[i] == 2) ans += b[i];
    }
    return {ans, qtd};
}

pair<int, vector<int>> brute(int n, int w, vector<int> a, vector<int> b) {
    vector<vector<int>> dp(n+1, vector<int>(w+1, 1e18));
    auto tr = dp;
    dp[0][0] = 0;
    for (int i = 0; i < n; ++i) {
        tr[i+1][0] = 0, dp[i][0] = 0;
        for (int j = 1; j <= w; ++j) {
            tr[i+1][j] = 0, dp[i+1][j] = dp[i][j];
            if (ckmin(dp[i+1][j], dp[i][j-1] + a[i])) tr[i+1][j] = 1;
            if (j != 1 and ckmin(dp[i+1][j], dp[i][j-2] + b[i])) tr[i+1][j] = 2;
        }
    }
    vector<int> ans;
    int cur = w;
    for (int i = n; i; --i) {
        ans.pb(tr[i][cur]);
        cur -= tr[i][cur];
    }
    reverse(all(ans));
    return {dp[n][w], ans};
}

int32_t main() {_
#ifndef gato
    int n, w; cin >> n >> w;
    vector<int> a(n), b(n);
    for (int i = 0; i < n; ++i) cin >> a[i] >> b[i];
    //auto [ans, qtd] = solve(n, w, a, b);
    auto [ans, qtd] = solve(n, w, a, b);
    cout << ans << endl;
    for (int i = 0; i < n; ++i) cout << qtd[i];
    cout << endl;
#else
    int t = 1;
    while (true) {
        int n = rnd(1, 30), w = rnd(1, 2*n);
        vector<int> a(n), b(n);
        int L = 1000;
        for (int i = 0; i < n; ++i) {
            a[i] = rnd(1, L-1);
            b[i] = rnd(a[i]+1, L);
        }
        auto [c1, v1] = solve(n, w, a, b);
        auto [c2, v2] = brute(n, w, a, b);
        if (c1 != c2) {
            cout << "Wrong answer on test " << t << endl;
            cout << n << " " << w << endl;
            for (int i = 0; i < n; ++i) cout << a[i] << " " << b[i] << endl;
            cout << "Solve: " << c1 << " ";
            for (auto x : v1) cout << x;
            cout << endl;
            cout << "Brute: " << c2 << " ";
            for (auto x : v2) cout << x;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
