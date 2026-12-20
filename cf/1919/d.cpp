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
    vector<int> a(n), foi(n);
    vector<vector<int>> occ(n);
    vector<array<int, 2>> lt(n);
    for (int i = 0; i < n; ++i) lt[i][0] = i-1, lt[i][1] = i+1;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        occ[a[i]].pb(i);
    }
    if (sz(occ[0]) != 1) {
        cout << "No" << endl;
        return;
    }
    for (int i = n-1; i; --i) {
        queue<int> q;
        for (auto j : occ[i]) {
            if (lt[j][0] != -1 and a[lt[j][0]] == i-1) q.push(j), foi[j] = 1;
            else if (lt[j][1] != n and a[lt[j][1]] == i-1) q.push(j), foi[j] = 1;
        }
        while (!q.empty()) {
            int j = q.front(); q.pop();
            int x = lt[j][0], y = lt[j][1];
            if (x != -1) lt[x][1] = y;
            if (y != n) lt[y][0] = x;
            if (x != -1 and y != n) {
                if (a[x] == i and !foi[x]) q.push(x), foi[x] = 1;
                if (a[y] == i and !foi[y]) q.push(y), foi[y] = 1;
            }
        }
    }
    cout << (lt[occ[0][0]][0] == -1 and lt[occ[0][0]][1] == n ? "Yes" : "No") << endl;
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
