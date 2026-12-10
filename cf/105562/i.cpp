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

vector<int> reps, ps, crivo, sols;
vector<vector<int>> exps, pots; 
vector<ii> fix;

void solve() {
    int n; cin >> n;
    int l = 1, r = 1000000, cbr = 1;
    while (l <= r) {
        int md = l + (r-l+1)/2;
        if (md*md*md <= n) cbr = md, l = md+1;
        else r = md-1;
    }
    int ans = 0;
    if (fix[0].first <= n) {
        int idp = 0;
        l = 0, r = sz(fix)-1;
        while (l <= r) {
            int md = l + (r-l+1)/2;
            if (fix[md].first <= n) idp = md, l = md+1;
            else r = md-1;
        }
        ans += fix[idp].second;
    }
    ans -= reps[cbr];
    cout << ans << endl;
}

int32_t main() {_
    vector<vector<int>> cur(3, vector<int>(3));
    sols.resize(60);
    const int mx = 1000000;
    exps.resize(mx+1), crivo.resize(mx+1), reps.resize(mx+1);
    for (int S = 3; S < 60; S += 3) {
        for (int a = 0; a <= S; ++a) {
            cur[0][0] = a;
            for (int b = 0; a+b <= S; ++b) {
                cur[0][1] = b;
                for (int c = 0; a+c <= S; ++c) {
                    cur[1][0] = c;
                    for (int d = 0; max({a, b, c})+d <= S; ++d) {
                        cur[1][1] = d;
                        cur[0][2] = S-a-b;
                        cur[1][2] = S-c-d;
                        cur[2][0] = S-a-c;
                        cur[2][1] = S-b-d;
                        cur[2][2] = S-a-d;
                        if (cur[2][0]+cur[1][1]+cur[0][2] == S and cur[2][0]+cur[2][1]+cur[2][2] == S) {
                            sols[S]++;
                        }
                    }
                }
            }
        }
    }
    // XY = a^2
    // A, B, C
    // a, X, Y
    // B+C=2A
    //
    // B <= A+C
    // B <= (B+C)/2 + C
    // 2B <= B+C + 2C
    // B <= 3C
    // C <= 3B
    // C <= A+B
    // B <= 2C
    // C <= 2B
    // 2/3 A <= B, C <= 4/3 A
    //
    // B     B  A+C-B
    // 2C-B  A  2B-C
    // A+B-C C  C
    //
    // X         X          (aY/X)
    // (Y^2/X)   a          (X^2/Y)
    // (aX/Y)    Y              Y
    for (int i = 2; i <= mx; ++i) {
        if (!crivo[i]) {
            ps.pb(i);
            for (int j = i; j <= mx; j += i) {
                if (crivo[j] == 0) crivo[j] = i;
            }
            int P = i * i * i, cc = P;
            vector<int> w = {P};
            while (cc <= 1e18/P) cc *= P, w.pb(cc);
            pots.pb(w);
        }
        int p = crivo[i];
        exps[i] = exps[i/p];
        if (crivo[i/p] == p) {
            exps[i].back()++;
        } else {
            exps[i].pb(1);
        }
    }
    auto go = [&] (auto&& self, int prod, int ways, int pw, int start) -> void {
        if (pw == 19) {
            fix.pb({prod, ways});
            return;
        }
        self(self, prod, ways, pw+1, 0);
        for (int i = start; sz(pots[i]) > pw and i < sz(ps); ++i) {
            if (prod % ps[i] == 0) continue;
            if (prod > 1e18 / pots[i][pw]) break;
            self(self, prod * pots[i][pw], ways * sols[3*(pw+1)], pw, i+1);
        }
    };
    go(go, 1, 1, 0, 0);
    sort(all(fix));
    for (int i = 1; i < sz(fix); ++i) fix[i].second += fix[i-1].second;
    

    reps[1] = 1;

    for (int x = 2; x <= 1000000; ++x) {
        int d1 = 1, d2 = 1, d3 = 1;
        for (auto d : exps[x]) {
            d1 *= ( 3*d/2 - (d+1)/2 + 1);
            d2 *= (2 * d + 1);
            d3 *= ( 4*d/3 - (2*d+2)/3 + 1);
        }
        reps[x] = reps[x-1] + 2 * (d1 + d2) + 4 * (d3-1) - 3;
    }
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
