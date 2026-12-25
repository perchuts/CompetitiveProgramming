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
    int n, m; cin >> n >> m;
    vector<int> b(n);
    string s; cin >> s;
    for (auto& x : b) cin >> x;
    // a sum is fixed when: s[0] = S, s[n-1] = P, s[i] = P, s[i+1] = S
    set<int> check;
    vector<int> can(n);
    auto compute = [&] (int sum) {
        if (check.find(sum) != end(check)) return mint(0);
        //cout << "checking: " << sum << endl;
        check.insert(sum);
        vector<mint> dp(2);
        dp[0] = 1;
        // 0 = P, 1 = S
        for (int i = 0; i < n; ++i) {
            vector<mint> ndp(2);
            if (s[i] == 'P' or s[i] == '?') {
                // PP
                int z = (i == 0 ? b[i] : b[i] - b[i-1]);
                if (abs(z) <= m) ndp[0] += dp[0];
                // SP
                if (i) {
                    z = b[i-1] + b[i] - sum;
                    if (abs(z) <= 2*m) ndp[0] += dp[1];
                }
            }
            if (s[i] == 'S' or s[i] == '?') {
                // SS
                if (i) {
                    int z = b[i-1] - b[i];
                    if (abs(z) <= m) ndp[1] += dp[1];
                }
                // PS
                int z = (i == 0 ? b[i] : b[i-1] + b[i]);
                if (z == sum) ndp[1] += dp[0];
            }
            swap(dp, ndp);
        }
        mint ans = (b[n-1] == sum ? dp[0] : 0) + (abs(b[n-1]) <= m ? dp[1] : 0);
        //cout << "ans = " << ans << endl;
        return ans;
        // there is one last transition i guess!
    };
    mint ans = compute(b[0]) + compute(b[n-1]);
    for (int i = 0; i < n-1; ++i) ans += compute(b[i] + b[i+1]);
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
