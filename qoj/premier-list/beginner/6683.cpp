#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define sz(x) (int) x.size()
#define endl '\n'
#define pb push_back
#define _ ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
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

string solve(int n, int k, string t) {
    auto solver = [&] (string s) {
        auto get = [&] (int b, int a) {
            int z = a-b-1;
            int c = 0;
            if (s[a] == s[b]) z += ((a-b) % 2 == 0);
            else z += ((a-b) % 2 == 1), c++;
            return pair(z, c);
        };
        int lp = 0, c = 0;
        auto can = [&] () {
            if (k < c or (k-c)%2) return false;
            return (k <= c + lp);
        };
        bool foi = 0;
        for (int i = 1; i < n; ++i) {
            if (s[i] != '?' and s[i-1] != '?' and s[i] != s[i-1]) c++;
        }
        for (int l = 0, r = 0; r != n; l = r) {
            if (s[r] != '?') { r++; continue; }
            foi = 1;
            while (s[l] == s[r]) r++;
            auto [z, cc] = get(l-1, r);
            lp += z-cc, c += cc;
        }
        if (!foi) return (k != c ? string(1, '2') : s);
        for (int l = 0, r = 0; l != n; l = r) {
            if (s[r] != '?') { r++; continue; }
            while (s[l] == s[r]) r++;
            {
                auto [z, cc] = get(l-1, r);
                lp -= z-cc, c -= cc;
            }
            for (int i = l; i < r; ++i) {
                {
                    s[i] = '0';
                    auto [z, cc] = get(i, r);
                    lp += z-cc, c += cc + (s[i] != s[i-1]);
                    if (!can()) c -= (s[i] != s[i-1]), s[i] = '?';
                    lp -= z-cc, c -= cc;
                }
                if (s[i] == '?') {
                    s[i] = '1';
                    auto [z, cc] = get(i, r);
                    lp += z-cc, c += cc + (s[i] != s[i-1]);
                    if (!can()) return string(1, '2');
                    lp -= z-cc, c -= cc;
                }
            }
            c += (s[r-1] != s[r]);
        }
        return s;
    };
    string ans = "2";
    for (char i = '0'; i < '2'; ++i) {
        if (t[0] != i and t[0] != '?') continue;
        for (char j = '0'; j < '2'; ++j) {
            if (t[n-1] != j and t[n-1] != '?') continue;
            char a = t[0], b = t[n-1];
            t[0] = i, t[n-1] = j;
            ckmin(ans, solver(t));
            t[0] = a, t[n-1] = b;

        }
    } 
    return (ans[0] == '2' ? "Impossible" : ans);
}

string brute(int n, int k, string s) {
    vector<int> ids;
    for (int i = 0; i < n; ++i) if (s[i] == '?') ids.pb(i);
    auto check = [&] () {
        int t = 0;
        for (int i = 1; i < n; ++i) t += (s[i] != s[i-1]);
        return (t == k);
    };
    string L = "Impossible";
    if (ids.empty()) {
        return (check() ? s : L);
    }
    string opt = "2";
    for (int i = 0; i < (1 << sz(ids)); ++i) {
        for (int j = 0; j < sz(ids); ++j) {
            s[ids[j]] = char('0' + (i>>j&1));
        }
        if (check()) ckmin(opt, s);
    }
    if (opt == "2") opt = L;
    return opt;
};

int32_t main() {_
#ifndef gato
    int t = 1; cin >> t;
    while(t--) {
        int n, k; cin >> n >> k;
        string s; cin >> s;
        cout << solve(n, k, s) << endl;
    }
#else
    int t = 1;
    while (true) {
        int n = rnd(1, 15), k = rnd(0, n-1);
        string s(n, '?');
        string z = "01?";
        for (auto& x : s) x = z[rnd(0, 2)];
        string my = solve(n, k, s), ans = brute(n, k, s);
        if (my != ans) {
            cout << "Wrong answer on test " << t << endl;
            cout << n << " " << k << endl;
            cout << s << endl;
            cout << "Solve: " << my << endl;
            cout << "Brute: " << ans << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
