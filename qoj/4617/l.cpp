#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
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

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int rnd(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}

int onde[maxn];


vector<int> solve(int n) {
    vector<int> qtd(n);
    vector<ii> intr;
    auto ask = [&] (int l, int r, bool rem = 1) {
int x = 0;
#ifndef gato
        cout << "? ";
        cout << l+1 << " " << r+1 << endl;
        cin >> x;
#else
        for (int i = 0; i < n-1; ++i) {
            if (l <= min(onde[i], onde[i+1]) and max(onde[i], onde[i+1]) <= r) x++;
        }
#endif

        if (rem) {
            for (auto [lx, rx] : intr) {
                if (l <= lx and rx <= r) --x;
            }
        }
        return x;
    };
    int lst = 0;
    for (int i = n-2; ~i; --i) {
        int nxt = ask(i, n-1);
        qtd[i] = nxt-lst;
        lst = nxt;
    }
    vector<vector<int>> g(n);
    for (int i = n-2; ~i; --i) {
        while (qtd[i]) {
            int l = i+1, r = n-1, ans = -1;
            while (l <= r) {
                int md = l + (r-l+1)/2;
                if (ask(i, md)) ans = md, r = md-1;
                else l = md+1;
            }
            assert(ans != -1);
            intr.pb({i, ans});
            g[i].pb(ans), g[ans].pb(i);
            qtd[i]--;
        }
    }
    vector<int> ans(n);
    int root = -1;
    for (int i = 0; i < n; ++i) {
        if (sz(g[i]) == 1) { root = i; break; }
    }
    ans[root] = 1;
    auto dfs = [&] (auto&& self, int u) -> void {
        for (auto v : g[u]) {
            if (ans[v]) continue;
            ans[v] = 1 + ans[u];
            self(self, v);
        }
    };
    dfs(dfs, root);
    return ans;
}

int32_t main() {_
#ifndef gato
    int n; cin >> n;
    auto ans = solve(n);
    cout << "! ";
    for (auto x : ans) cout << x << " ";
    cout << endl;
#else
    int t = 1;
    while (true) {
        int n = rnd(2, 150);
        vector<int> p(n); iota(all(p), 0); shuffle(all(p), rng);
        for (int i = 0; i < n; ++i) onde[p[i]] = i;
        if (onde[n-1] < onde[0]) swap(p[onde[n-1]], p[onde[0]]), swap(onde[n-1], onde[0]);
        //cout << "case: ";
        //cout << n << endl;
        //for (auto x : p) cout << x+1 << " ";
        //cout << endl;
        auto my = solve(n);
        for (auto& x : my) x--;
        if (my != p) {
            cout << "Wrong answer on test " << t << endl;
            cout << "Solve: ";
            for (auto x : my) cout << x << " ";
            cout << endl;
            cout << "Answer: ";
            for (auto x : p) cout << x << " ";
            cout << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
