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
const int mod = (119<<23)+1;
const int maxn = 3e5+100;

template<typename X, typename Y> bool ckmin(X& x, const Y& y) { return (y < x) ? (x=y,1):0; }
template<typename X, typename Y> bool ckmax(X& x, const Y& y) { return (x < y) ? (x=y,1):0; }

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int rnd(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}
// Z
// 
// z[i] = lcp(s, s[i..n))
//
// Complexidades:
// z - O(|s|)
// match - O(|s| + |p|)

vector<int> get_z(string s) {
	int n = s.size();
	vector<int> z(n, 0);

	int l = 0, r = 0;
	for (int i = 1; i < n; i++) {
		if (i <= r) z[i] = min(r - i + 1, z[i - l]);
		while (i + z[i] < n and s[z[i]] == s[i + z[i]]) z[i]++;
		if (i + z[i] - 1 > r) l = i, r = i + z[i] - 1;
	}

	return z;
}

inline void adc(int& x, int y) {
    x += y;
    if (x >= mod) x -= mod;
}

struct Bit {
    vector<array<int, 4>> B;
    int n;


    Bit (int n_) {
        n = n_;
        B.resize(n+1);
        for (int i = 0; i <= n; ++i) B[i] = {0, 0, 0, 0};
    }

    void add(int i, array<int, 4> a) {
        ++i;
        while (i <= n) {
            for (int j = 0; j < 4; ++j) adc(B[i][j], a[j]);
            i += i & (-i);
        }
    }

    array<int, 4> query(int i) {
        ++i;
        array<int, 4> ans{0, 0, 0, 0};
        while (i) {
            for (int j = 0; j < 4; ++j) adc(ans[j], B[i][j]);
            i -= i & (-i);
        }
        return ans;
    }
};

void solve() {
    string s; cin >> s;
    int n = s.size();
    auto z = get_z(s);
    reverse(all(s));
    auto zr = get_z(s);
    reverse(all(zr));
    // z[i] = maior prefixo de s[i..n) tbm prefixo de s
    vector<int> L(n), R(n);
    // zr[i] = maior sufixo de s[1..i] tbm sufixo de s
    // what if "TO" has size i?
    // what are some valid sizes for t?
    // z[n-i] >= t (constraint on "T")
    // zr[n-1-i] >= i-t (constraint on "O")
    // mixing them together: i - zr[n-i-1] <= t <= z[n-i]
    // ok, perfect. then for a fixed i, we know which values are consistent, at least for the "TO". now we need to deal with where the second T appears.
    // for some j to be a possible start, we need z[j] >= t
    // i.e., we want intersection of two intervals. but then we need some dirty formula.
    // because j itself has its interval.
    //                                                            
    //
    //                                                            n-2i-3 >= t
    for (int i = 1; i < n; ++i) {
        L[i] = i - zr[n-i-1], R[i] = z[n-i];
        ckmin(R[i], i-1);
        ckmin(R[i], n-2*i-3);
        ckmax(L[i], 1);
    }
    Bit bit(n);
    int lst = n-1;
    for (int i = 2; i < n; ++i) {
        int r = min(z[i], i-1);
        if (r > 0) {
            array<int, 4> a;
            a[0] = 1, a[1] = r, a[2] = n-1-i, a[3] = r * (n-1-i) % mod;
            bit.add(r, a);
        }
    }
    auto get = [&] (int l, int r) {
        auto a1 = bit.query(r);
        auto a2 = bit.query(l-1);
        for (int i = 0; i < 4; ++i) {
            a1[i] -= a2[i];
            if (a1[i] < 0) a1[i] += mod;
        }
        return a1;
    };
    int ans = 0;
    for (int i = 2; i < n; ++i) {
        while (lst > max(1LL, n-2-2*i)) {
            int r = min(z[lst], lst-1);
            if (r > 0) {
                array<int, 4> a;
                a[0] = (mod-1), a[1] = (mod-r), a[2] = (mod-(n-1-lst)), a[3] = ((-r*(n-1-lst))%mod+mod)%mod;
                bit.add(r, a);
            }
            lst--;
        }
        if (L[i] > R[i]) continue;
        // (i, t, j): L[i] <= t <= R[i], t <= z[j], t+1 <= j <= n-2i-3
        //  score of this nigga: n -j -2i -1
        {
            auto a = get(R[i], n-1);
            int c = R[i]-L[i]+1;
            // value: c * (n-j-1-2i)
            ans = (ans + c * (a[2] -2*a[0]*i)) % mod;
        }
        //[w]w[w]ww[ww][w][ww]
        //[ww]w[ww]w[w][ww][w]
        if (L[i] < R[i]) {
            auto a = get(L[i], R[i]-1);
            // (Z[j] - L[i] + 1) * (n-j-2i-1)
            int c = -L[i]+1;
            ans = (ans + c * (a[2] -2*a[0]*i)) % mod;
            ans = (ans + (a[1] * (-2*i) + a[3])) % mod;
        }
        ans %= mod;
    }
    // TTESOTO
    ans = (ans + mod) % mod;
    cout << ans << endl;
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
