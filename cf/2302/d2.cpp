#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
#define endl '\n'
#define int ll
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

vector<int> solve(int n, vector<int> A, vector<int> B) {
    vector<int> ans;
    for (int tries = 0, sgn = 1; tries < 2; ++tries, sgn *= -1) {
        vector<int> a = A, b = B, z(n);
        for (auto& x : a) x *= sgn;
        for (auto& x : b) x *= sgn;
        auto ps = b;
        for (int i = 1; i < n-2; ++i) ps[i] += ps[i-1];
        z[2] = b[0];
        bool ok = 1;
        for (int i = 3; i < n; ++i) {
            z[i] = z[i-1] + ps[i-2];
            if (abs(z[i]) > 1e18) { ok = 0; break; }
        }
        if (!ok) continue;
        int cfm;
        auto test = [&] (int x) {
            vector<int> pshift(n);
            for (int i = 0; i < n; ++i) pshift[i] = z[i] - (i-1)*x;
            int mni = min_element(all(pshift)) - begin(pshift), S = 0, delta = *min_element(all(a)) - pshift[mni];
            for (auto& x : pshift) x += delta;
            int d = *max_element(all(pshift)) - *min_element(all(pshift));
            cfm = max_element(all(pshift)) - begin(pshift);
            for (int i = 0; i < n; ++i) S += pshift[i], ckmin(S, 1e18); 
            return tuple{S, mni-1, d, pshift};
        };
        int S = 0;
        for (auto x : a) S += x;
        auto upd_ans = [&] (int opt) {
            auto [s2, fds, fds2, p] = test(opt);
            auto p2 = p; sort(all(p2)); auto a2 = a; sort(all(a2));
            if (p2 == a2) {
                ans = p;
                for (auto& x : ans) x *= sgn;
            }
        };
        int split = -1, split2 = -1;
        {
            int l = 0, r = 2e9+59;
            while (l <= r) {
                int md = l + (r-l+1)/2;
                auto [sx, cf, fds, p] = test(md);
                if (cf <= (n-3)/2) split = md, l = md+1;
                else r = md-1;
            };
            l = 0, r = split;
            while (l <= r) {
                int md = l + (r-l+1)/2;
                auto [sx, cf, fds, p] = test(md);
                if (cf >= (n-3)/2) split2 = md, r = md-1;
                else l = md+1;
            };
        }
        if (split != -1 and n % 2 == 1 and get<1>(test(split)) == (n-3)/2) {
            int split3 = split2-1;
            {
                int l = split2, r = split;
                while (l <= r) {
                    int md = l + (r-l+1)/2;
                    test(md);
                    if (cfm > (n-3)/2) split3 = md, l = md+1;
                    else r = md-1;
                }
            }
            int d = *max_element(all(a)) - *min_element(all(a));
            {
                int l = split2, r = split3, opt = 0; 
                while (l <= r) {
                    int md = l + (r-l+1)/2;
                    auto [sx, cf, d2, p] = test(md);
                    if (d2 <= d) opt = md, r = md-1;
                    else l = md+1;
                };
                upd_ans(opt);
            }
            {
                int l = split3+1, r = split, opt = 0; 
                while (l <= r) {
                    int md = l + (r-l+1)/2;
                    auto [sx, cf, d2, p] = test(md);
                    if (d2 >= d) opt = md, r = md-1;
                    else l = md+1;
                };
                upd_ans(opt);
            }
        }
        {
            int l = 0, r = split, opt = 0;
            while (l <= r) {
                int md = l + (r-l+1)/2;
                auto [sx, cf, fds, p] = test(md);
                if (sx <= S) opt = md, r = md-1;
                else l = md+1;
            }
            upd_ans(opt);
        }
        {
            int l = split+1, r = 2e9+59, opt = split+1;
            while (l <= r) {
                int md = l + (r-l+1)/2;
                auto [sx, cf, fds, p] = test(md);
                if (sx <= S) opt = md, l = md+1;
                else r = md-1;
            }
            upd_ans(opt);
        }
    }
    return ans;
}

int32_t main() {_
#ifndef gato
    int t = 1; cin >> t;
    while(t--) {
        int n; cin >> n;
        vector<int> A(n), B(n-2);
        for (auto& x : A) cin >> x;
        for (auto& x : B) cin >> x;
        auto ans = solve(n, A, B);
        if (ans.empty()) cout << -1 << endl;
        else { for (auto x : ans) cout << x << " "; cout << endl; }
    }
#else
    int t = 1;
    while (true) {
        int n = rnd(200000, 200000);
        vector<int> A(n);
        for (auto& x : A) x = rnd(-1e9, 1e9);
        auto a = A; shuffle(all(a), rng);
        vector<int> B(n-2);
        for (int i = 0; i < n-2; ++i) B[i] = a[i] - 2 * a[i+1] + a[i+2];
        auto my = solve(n, A, B);
        bool ok = !my.empty();
        if (!my.empty()) {
            vector<int> b2(n-2);
            for (int i = 0; i < n-2; ++i) b2[i] = my[i] - 2 * my[i+1] + my[i+2];
            ok &= b2 == B;
        }
        if (!ok) {
            cout << "Wrong answer on test " << t << endl;
        cout << 1 << endl;
            cout << n << endl;
            for (auto x : A) cout << x << " ";
            cout << endl;
            for (auto x : B) cout << x << " ";
            cout << endl;
            cout << "solve: ";
            for (auto x : my) cout << x << " ";
            cout << endl;
            cout << "possible answer: ";
            for (auto x : a) cout << x << " ";
            cout << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
