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
// Aritmetica Modular
//
// O mod tem q ser primo

template<int p> struct mod_int {
	ll expo(ll b, ll e) {
		ll ret = 1;
		while (e) {
			if (e % 2) ret = ret * b % p;
			e /= 2, b = b * b % p;
		}
		return ret;
	}
	ll inv(ll b) { return expo(b, p-2); }

	using m = mod_int;
	int v;
	mod_int() : v(0) {}
	mod_int(ll v_) {
		if (v_ >= p or v_ <= -p) v_ %= p;
		if (v_ < 0) v_ += p;
		v = v_;
	}
	m& operator +=(const m& a) {
		v += a.v;
		if (v >= p) v -= p;
		return *this;
	}
	m& operator -=(const m& a) {
		v -= a.v;
		if (v < 0) v += p;
		return *this;
	}
	m& operator *=(const m& a) {
		v = v * ll(a.v) % p;
		return *this;
	}
	m& operator /=(const m& a) {
		v = v * inv(a.v) % p;
		return *this;
	}
	m operator -(){ return m(-v); }
	m& operator ^=(ll e) {
		if (e < 0) {
			v = inv(v);
			e = -e;
		}
		v = expo(v, e);
		// possivel otimizacao:
		// cuidado com 0^0
		// v = expo(v, e%(p-1)); 
		return *this;
	}
	bool operator ==(const m& a) { return v == a.v; }
	bool operator !=(const m& a) { return v != a.v; }

	friend istream& operator >>(istream& in, m& a) {
		ll val; in >> val;
		a = m(val);
		return in;
	}
	friend ostream& operator <<(ostream& out, m a) {
		return out << a.v;
	}
	friend m operator +(m a, m b) { return a += b; }
	friend m operator -(m a, m b) { return a -= b; }
	friend m operator *(m a, m b) { return a *= b; }
	friend m operator /(m a, m b) { return a /= b; }
	friend m operator ^(m a, ll e) { return a ^= e; }
};

typedef mod_int<(int)mod> mint;

void solve() {
    int n; cin >> n;
    vector<mint> dp(n+1);
    dp[1] = dp[0] = 1;
    for (int i = 2; i <= n; ++i) dp[i] = dp[i-1] + (i-1) * dp[i-2];
    vector<mint> fat(n+1, 1), ifat(n+1), ipw(n+1, 1);
    mint inv2 = mint(1)/2;
    for (int i = 1; i <= n; ++i) ipw[i] = inv2 * ipw[i-1], fat[i] = i * fat[i-1];
    ifat[n] = mint(1)/fat[n];
    for (int i = n-1; ~i; --i) ifat[i] = (i+1) * ifat[i+1];
    auto ncr = [&] (int a, int b) {
        if (a < b or b < 0) return mint(0);
        return fat[a] * ifat[b] * ifat[a-b];
    };
    mint ans = 0;
    for (int k = 0; 2 * k <= n; k += 2) {
        mint ways = ncr(n-k, k) * fat[k] * ifat[k/2] * dp[n-2*k];
        ans += ways;
    }
    cout << ans << endl;
}

int32_t main() {_
    //for (int n = 1; n <= 12; ++n) {
    //    vector<int> p(n);
    //    iota(all(p), 0);
    //    int x1 = 0, x2 = 0;
    //    do {
    //        vector<int> invp(n);
    //        for (int i = 0; i < n; ++i) invp[p[i]] = i;
    //        bool ok = 1;
    //        for (int i = 0; i < n; ++i) ok &= (abs(p[i] - invp[i]) <= 1);
    //        bool ok2 = 1;
    //        for (int i = 0; i < n; ++i) {
    //            ok2 &= (p[p[p[p[i]]]] == i);
    //            ok2 &= (abs(p[p[i]] - i) <= 1);
    //        }
    //        x1 += ok;
    //        x2 += ok2;
    //        x1 %= mod;
    //        x2 %= mod;

    //    } while (next_permutation(all(p)));
    //    cout << x1 << " " << x2 << endl;
    //}
    //exit(0);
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
