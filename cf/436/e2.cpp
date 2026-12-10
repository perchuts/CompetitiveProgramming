#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define endl '\n'
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
#define int ll
#define gato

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
    priority_queue<ii> pq;
    {
        vector<int> ord(n); iota(all(ord), 0); sort(all(ord), [&] (int x, int y) {
            return pair{b[x], a[x]} < pair{b[y], a[y]};
        });
        auto aa = a;
        auto bb = b;
        for (int i = 0; i < n; ++i) a[i] = aa[ord[i]], b[i] = bb[ord[i]];
    }

    if (w & 1) {
        int opt = 0, id = -1;
        for (int i = 0; 2 * i < w; ++i) {
            qtd[i] = 2;
            if (ckmax(opt, b[i] - a[i])) id = i;
        }
        for (int i = 0; 2 * i < w; ++i) {
            if (id == i) qtd[i]--, pq.push({a[i], i});
            else pq.push({b[i]-a[i], i});
        }
    } else {
        for (int i = 0; 2 * i < w; ++i) {
            qtd[i] = 2;
            pq.push({b[i]-a[i], i});
        }
    }
    for (int i = (w+1)/2; i < n; ++i) {
        if (pq.top().first > a[i]) {
            auto [v, j] = pq.top(); pq.pop();
            qtd[j]--;
            if (qtd[j]) pq.push({a[j], j});
            if (!pq.empty() and pq.top().first > b[i]-a[i]) {
                auto [vv, jj] = pq.top(); pq.pop();
                qtd[jj]--;
                if (qtd[jj]) pq.push({a[jj], jj});
                pq.push({b[i]-a[i], i});
                qtd[i] = 2;
            } else {
                pq.push({a[i], i});
                qtd[i] = 1;
            }
        }
    }
    vector<int> z;
    int q2 = 0;
    for (int i = 0; i < n; ++i) {
        if (qtd[i] & 1) continue;
        z.pb(i);
        q2 += (qtd[i] == 2);
        qtd[i] = 0;
    }
    sort(all(z), [&] (int x, int y) { return b[x] < b[y]; });
    for (int i = 0; i < q2; ++i) qtd[z[i]] = 2;
    vector<ii> xx, yy;
    for (int i = 0; i < n; ++i) {
        if (qtd[i] == 2) xx.pb({b[i], i});
        else if (qtd[i] == 0) yy.pb({a[i], i});
        else yy.pb({b[i]-a[i], i});
    }
    sort(rbegin(xx), rend(xx));
    sort(rbegin(yy), rend(yy));
    for (int i = 0; i < sz(xx) and sz(yy) > 1; ++i) {
        auto [c, i1] = yy.back();
        yy.pop_back();
        auto [cc, i2] = yy.back();
        yy.pop_back();
        if (c + cc >= xx[i].first) break;
        qtd[xx[i].second] = 0;
        qtd[i1]++, qtd[i2]++;
    }
    xx.clear(), yy.clear();
    for (int i = 0; i < n; ++i) {
        if (qtd[i] == 0) yy.pb({b[i], i});
        else if (qtd[i] == 1) xx.pb({a[i], i});
        else xx.pb({b[i]-a[i], i});
    }
    sort(rbegin(xx), rend(xx));
    sort(rbegin(yy), rend(yy));
    for (int i = 0; i < sz(xx)-1 and !yy.empty(); i += 2) {
        auto [c, i1] = yy.back();
        yy.pop_back();
        if (c >= xx[i].first + xx[i+1].first) break;
        qtd[xx[i].second]--, qtd[xx[i+1].second]--;
        qtd[i1] = 2;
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
    auto [ans, qtd] = brute(n, w, a, b);
    cout << ans << endl;
    for (int i = 0; i < n; ++i) cout << qtd[i];
    cout << endl;
#else
    int t = 1;
    while (true) {
        int n = rnd(1, 3), w = rnd(1, 2*n);
        vector<int> a(n), b(n);
        int L = 10;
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
