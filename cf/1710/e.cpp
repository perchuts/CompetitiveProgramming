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
    vector<int> a(n), b(m);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;
    int px = a[0], py = b[0];
    sort(all(a)), sort(all(b));
    for (int i = 0; i < n; ++i) if (px == a[i]) { px = i; break; }
    for (int i = 0; i < m; ++i) if (py == b[i]) { py = i; break; }
    vector<int> c(n), d(m), e(m+2);
    int l = 2, r = a[px] + b[py] - 1, ans = r + 1;
    auto win = [&] (int x) {
        for (int i = 0; i <= m; ++i) e[i] = 0;
        for (int i = 0; i < m; ++i) d[i] = 0;
        int ptr = m-1;
        for (int i = 0; i < n; ++i) {
            while (ptr != -1 and a[i] + b[ptr] > x) ptr--;
            c[i] = 1+ptr;
            if (ptr != -1) d[ptr]++;
        }
        for (int i = m-2; i >= 0; --i) d[i] += d[i+1];
        for (int i = 0; i < n; ++i) e[m-c[i]+1]++;
        int qc = 0, qr = 0, ps = 0;
        for (int i = 0; i < m; ++i) qc += n - d[i];
        int opt = qc, opt2 = 0;
        for (int i = 0; i < m; ++i) {
            ps += e[i+1];
            qr += ps;
            qc -= n - d[i];
            ckmax(opt, qc + qr);
        }
        qc = qr = ps = 0;
        for (int i = 0; i < m; ++i) qc += n - d[i];
        for (int i = py; i; --i) swap(d[i], d[i-1]);
        for (int i = 0; i < m; ++i) {
            ps += e[i+1];
            qr += ps;
            qc -= n - d[i];
            ckmax(opt2, qc + qr);
        }
        qc = qr = ps = 0;
        for (int i = 0; i < py; ++i) swap(d[i], d[i+1]);
        for (int i = 0; i <= m; ++i) e[i] = 0;
        for (int i = 0; i < n; ++i) e[m-c[i]+1]++;
        for (int i = 0; i < m; ++i) qc += n - d[i];
        if (m-c[px] == 0) ckmax(opt2, qc);
        for (int i = 0; i < m; ++i) {
            ps += e[i+1];
            qr += ps;
            qc -= n - d[i];
            if (i+1 >= m-c[px]) ckmax(opt2, qc + qr);
        }
        return (opt2 == opt);
    };
    while (l <= r) {
        int md = l + (r-l+1)/2;
        if (win(md)) ans = md, r = md-1;
        else l = md+1;
    }
    cout << ans << endl;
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
