#include <bits/stdc++.h>
#define all(x) begin(x), end(x)
#define sz(x) (int) x.size()
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
#define int short int

using namespace std;

using ii = pair<int,int>;

int deg[500];

int solve(int n) {

    auto query = [&] (vector<int>& qq) {
        cout << "? ";
        cout << sz(qq) << " ";
        for (auto x : qq) cout << x+1 << " ";
        cout << endl;
        string s; cin >> s;
        return (s[0] == 'Y');
    };
    vector<int> f, nf;
    for (int i = 0; i < n; ++i) {
        if (deg[i] == 1) f.pb(i);
        else nf.pb(i);
    }
    auto F = f;
    while (true) {
        int x = sz(f) + sz(nf);
        if (sz(f) > sz(nf)) {
            if (sz(f) <= 2) break;
            vector<int> qq;
            for (int i = 0; i < (x+1)/2; ++i) qq.pb(f[i]);
            int k = query(qq);
            if (k) {
                nf.clear();
                f.resize((x+1)/2);
            } else {
                reverse(all(f));
                for (int i = 0; i < (x+1)/2; ++i) f.pop_back();
            }
        } else {
            if (sz(nf) == 1) break;
            vector<int> qq = F;
            for (int i = x/2; i < sz(nf); ++i) qq.pb(nf[i]);
            int k = query(qq);
            if (k) {
                reverse(all(nf));
                for (int i = 0; i < x/2; ++i) nf.pop_back();
            } else {
                f.clear();
                nf.resize(x/2);
            }
        }
    }
    int x = sz(f) + sz(nf);
    if (x == 1) {
        if (!f.empty()) return f[0];
        return nf[0];
    }
    if (x == 2) {
        if (f.size() == 2) {
            int other = -1;
            for (auto i : F) if (i != f[0] and i != f[1]) other = i;
            vector<int> v = {other, f[0]};
            return (query(v) ? f[0] : f[1]);
        }
        return (query(F) ? f[0] : nf[0]);
    }
    assert(x == 3);
    if (query(F)) {
        int other = -1;
        for (auto i : F) if (i != f[0] and i != f[1]) other = i;
        vector<int> v = {other, f[0]};
        return (query(v) ? f[0] : f[1]);
    }
    return nf[0];
}

int32_t main() {_
    int n; cin >> n;
    for (int i = 0; i < n-1; ++i) {
        int u, v; cin >> u >> v;
        deg[u-1]++, deg[v-1]++;
    }
    int ans = solve(n);
    cout << "! " << ans+1 << endl;
}
