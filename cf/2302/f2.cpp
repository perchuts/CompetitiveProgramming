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
    int n; cin >> n;
    vector<ii> intr(n);
    for (auto& [x, y] : intr) cin >> x >> y;
    vector<int> ord(n); iota(all(ord), 0);
    sort(all(ord), [&] (int x, int y) { return pair{intr[x].second, -intr[x].first} < pair{intr[y].second, -intr[y].first}; });
    vector<int> ind_set, ind(n);
    int cr = 0;
    for (auto i : ord) {
        auto [li, ri] = intr[i];
        if (cr < li) ind_set.pb(i), cr = ri, ind[i] = 1;
    }
    // now greedy assignment
    int m = sz(ind);
    vector<vector<ii>> ev(m+1);
    for (int i = 0; i < n; ++i) {
        if (ind[i]) continue;
        auto [li, ri] = intr[i];
        {
            int l = 0, r = m-1, pos = -1;
            while (l <= r) {
                int md = l + (r-l+1)/2;
                if (li <= intr[ind_set[md]].second) pos = md, r = md-1;
                else l = md+1;
            }
            assert(pos != -1);
            ev[pos].pb({i, 1});
        }
        {
            int l = 0, r = m-1, pos = m;
            while (l <= r) {
                int md = l + (r-l+1)/2;
                if (ri < intr[ind_set[md]].first) pos = md, r = md-1;
                else l = md+1;
            }
            assert(pos != -1);
            ev[pos].pb({i, 0});
        }
    }
    int ptr = 0;
    vector<int> match(n, -1);
    set<ii> s;
    bool ok = 1;
    for (int i = 0; i < m; ++i) {
        for (auto [id, type] : ev[i]) {
            if (type == 0) {
                if (match[id]) continue;
                s.erase({intr[id].second, id});
            } else {
                s.insert({intr[id].second, id});
            }
        }
        if (s.empty()) { ok = 0; break; }
        match[begin(s)->second] = i;
        match[i] = begin(s)->second;
        s.erase(begin(s));
    }
    if (!ok) {
        cout << "No" << endl;
        return;
    }
    s.clear();
    for (int i = 0; i < m; ++i) {
        for (auto [id, type] : ev[i]) {
            if (match[id] != -1) continue;
            if (type == 0) s.erase({intr[id].first, id});
            else s.insert({intr[id].first, id});
        }
        auto [l1, r1] = intr[ind_set[i]];
        auto [l2, r2] = intr[match[ind_set[i]]];
        if (r1 <= r2 or s.empty()) continue;
        auto [l3, idx] = *prev(end(s));
        if (l3 <= l1) continue;
        int r3 = intr[idx].second;
        assert(r2 < r3);
        int k = -1;
        for (int j = i-1; ; --j) {
            auto [l3, r3] = intr[ind_set[j]];
            auto [l4, r4] = intr[match[ind_set[j]]];
            if (r4 < r3) continue;
            k = j; 
            break;
        }
        for (int j = k; j < i; ++j) match[match[ind_set[j]]] = -1, match[ind_set[j]] = match[ind_set[j+1]];
        match[ind_set[i]] = idx;
        s.erase(prev(end(s)));
    }
    set<int> special;
    vector<int> ans(n);
    for (int i = 0; i < m; ++i) {
        auto [l1, r1] = intr[ind_set[i]];
        auto [l2, r2] = intr[match[ind_set[i]]];
        int choice = l1;
        if (l2 <= r1 and r1 <= r2) choice = r1;
        ans[ind_set[i]] = ans[match[ind_set[i]]] = choice;
        special.insert(choice);
    }
    for (int i = 0; i < n; ++i) {
        if (match[i] != -1) continue;
        auto [l, r] = intr[i];
        auto it = special.lower_bound(l);
        assert(it != end(special));
        assert((*it) <= r);
        ans[i] = *it;
    }
    cout << "Yes" << endl;
    for (auto x : ans) cout << x << " ";
    cout << endl;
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
