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

using ld = long double;

void solve() {
    int n; cin >> n;
    vector<vector<ld>> a(n-1, vector<ld>(n));
    for (int i = 0; i < n; ++i) {
        int x; cin >> x;
        for (int j = 0; j < x; ++j){
            int y; cin >> y; --y;
            a[y][i] = 1;
        }
    }
    vector<vector<ld>> c(n, vector<ld>(n));
    for (int i = 0; i < n; ++i) c[i][i] = 1;
    vector<int> pivot(n-1, -1);
    const ld eps = 1e-15;
    int pos = -1;
    for (int i = 0; i < n; ++i) {
        int choice = -1;
        for (int j = 0; j < n-1; ++j) {
            if (pivot[j] != -1) assert(abs(a[j][i]) < eps);
            else if (abs(a[j][i]) >= eps) choice = j;
        }
        if (choice == -1) { pos = i; break; }
        pivot[choice] = i;
        ld C = 1.0/a[choice][i];
        for (int j = 0; j < n-1; ++j) a[j][i] *= C;
        for (int j = 0; j < n; ++j) c[i][j] *= C;
        for (int j = 0; j < n; ++j) {
            if (i == j or abs(a[choice][j]) < eps) continue;
            for (int k = 0; k < n; ++k) c[j][k] -= a[choice][j] * c[i][k];
            for (int k = 0; k < n-1; ++k) a[k][j] -= a[k][i] * a[choice][j];
        }
    }
    assert(pos != -1);
    vector<ld> sol = c[pos];
    array<vector<int>, 2> ans;
    for (int i = 0; i < n; ++i) {
        if (abs(sol[i]) < eps) continue;
        ans[(sol[i] < 0)].pb(i);
    }
    for (int i = 0; i < 2; ++i) {
        cout << sz(ans[i]) << " ";
        for (auto x : ans[i]) cout << x+1 << " ";
        cout << endl;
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
