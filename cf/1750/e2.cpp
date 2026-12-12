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
    string s; cin >> s;
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        int mp = 0, S = 0;
        for (int j = i; j < n; ++j) {
            int val = (s[j] == '(' ? 1 : -1);
            S += val;
            ckmin(mp, S);
            // for each subarray, sum max(0ll, balance)
            // for each subarray, sum -mp
            ans += -mp + max(0LL, S);
        }
    }
    cout << ans << endl;
    return;
    vector<int> ps(n), mps(n+1);
    for (int i = 0; i < n; ++i) {
        if (i) ps[i] = ps[i-1];
        ps[i] += (s[i] == '(' ? 1 : -1);
    }
    vector<int> v = {n};
    for (int i = n-1; i >= 0; --i) {
        int val = (i ? ps[i-1] : 0);
        while (!v.empty() and ps[v.back()-1] >= val) v.pop_back();
        if (v.empty()) mps[i] = (n-i) * val;
        else mps[i] = (v.back()-i) * val + mps[v.back()];
        ans += (n-i) * val - mps[i];
    }
    vector<array<int, 2>> bit(n+1);
    auto add = [&] (int x, int k) {
        ++x;
        while (x <= n) bit[x][0] += k, bit[x][1]++, x += x & (-x);
    };
    auto query = [&] (int x) {
        ++x;
        array<int, 2> ret{0, 0};
        while (x) ret[0] += bit[x][0], ret[1] += bit[x][1], x -= x & (-x);
        return ret;
    };
    vector<int> ord(n);
    iota(all(ord), 0);
    sort(all(ord), [&] (int x, int y) { return ps[x] < ps[y]; });
    for (auto i : ord) {
        ans += max(0LL, ps[i]);
        auto ret = query(i);
        ans += ret[1] * ps[i] - ret[0];
        add(i, ps[i]);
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
