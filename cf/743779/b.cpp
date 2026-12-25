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
    auto query1 = [&] (vector<int> a) {
        cout << "? " << 1 << " ";
        for (auto x : a) cout << x << " ";
        cout << endl;
        int x; cin >> x;
        return x;
    };
    auto query2 = [&] (int x, int y) {
        cout << "? " << 2 << " " << x+1 << " " << y+1 << endl;
        int z; cin >> z;
        return z;
    };
    int n; cin >> n;
    vector<vector<int>> dd(n-1), adj(n-1);
    for (int i = 1; i < n-1; ++i) dd[query2(0, i)].pb(i);

    adj[0] = dd[0];
    for (auto x : dd[0]) adj[x].pb(0);
    int h = 1;
    vector<vector<int>> l;
    l[0] = {dd[0][0]};
    for (int i = 1; i < sz(dd[0]); ++i) {
        if (query2(dd[0][0], dd[0][i]) == 0) l[0].pb(dd[0][i]);
        else l[1].pb(dd[0][i]);
    }
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < sz(l[i]); ++j) for (int k = j+1; k < sz(l[i]); ++k) adj[l[i][j]].pb(l[i][k]), adj[l[i][k]].pb(l[i][j]);
    }
    // u ----- v
    //
    // l1 edges touches node u, l2 touches v
    // which nodes edges from dd[1] touches?
    //
    // need to use query1 to discover it.
    //
    // it is possible to force the diameter to pass through a fixed edge.
    // but if we assign long weights to each of the edges in dd[0], the diameter will choose to pass in the target "parent", and the other longest parent.
    // then how can we distinguish, for example, edges such that its parent is exactly the longest (or second longest) one?
    // i think that if we choose some leaf edge as the central point, we have solved the problem.
    for (int i = 1; i < n-1; ++i) {
    }
}

int32_t main() {_
#ifndef gato
    int t = 1; //cin >> t;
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
