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

typedef mod_int<(int)1e9+7> mint;

mint inv[10024];

mint dp[100][5005][26], add[5005][26], ps[100][5005][26];

void solve() {
    int n, l, k; cin >> n >> l >> k;
    vector ans(n, mint(0));
    for (int i = 0; i < n; ++i) for (int left = 1; left <= l; ++left) for (int bad = 0; bad <= k; ++bad) dp[i][left][bad] = ps[i][left][bad] = add[left][bad] = 0;
    dp[n-1][l][k] = 1;
    for (int left = l; ~left; --left) {
        for (int bad = k; ~bad; --bad) {
            mint acum = 0;
            for (int i = 0; i < n; ++i) {
                acum += ps[i][left][bad];
                ans[i] += acum + add[left][bad];
                mint p = dp[i][left][bad] + add[left][bad] + acum;
                if (left == 0) continue;
                if (bad) {
                    mint q = p*bad*inv[left+bad];
                    if (left > 1) q *= (left-1)*inv[left-1 + left+bad-1];
                    dp[(i+left)%n][left][bad-1] += q;
                }
                dp[(i+1)%n][left-1][bad] += inv[left+bad]*p, ans[(i+1)%n] += inv[left+bad]*p;
                if (left == 1) continue;
                {
                    mint q = p*(left-1)*inv[left+bad]*(left-1)*inv[left-1 + left+bad-1] * inv[left-1];
                    int ways = (left-1)/n;
                    add[left-1][bad] += q*ways;
                    int l = (i+2)%n, r = (l + left-1)%n;
                    if (l <= r) {
                        ps[l][left-1][bad] += q, ps[r][left-1][bad] -= q;
                    } else {
                        ps[l][left-1][bad] += q;
                        ps[0][left-1][bad] += q;
                        ps[r][left-1][bad] -= q;
                    }
                    // [i+2, i+2 + (left-1)%n) -> add 1!
                    for (int dist = 0; dist < n; ++dist) {
                        //dp[(i+2+dist)%n][left-1][bad] += q*(ways+ (dist < (left-1)%n));
                        //ans[(i+2+dist)%n] += q*(ways+ (dist < (left-1)%n));
                    }
                }
                {
                    mint q = p*(left-1+bad)*inv[left+bad]*(left-1+bad)*inv[left-1 + left-1+bad] * inv[left-1+bad];
                    int ways = (left+bad-1)/n;
                    add[left-1][bad] += q*ways;
                    int l = (i+2)%n, r = (l + left-1+bad)%n;
                    if (l <= r) {
                        ps[l][left-1][bad] += q, ps[r][left-1][bad] -= q;
                    } else {
                        ps[l][left-1][bad] += q;
                        ps[0][left-1][bad] += q;
                        ps[r][left-1][bad] -= q;
                    }
                    //for (int dist = 0; dist < n; ++dist) {
                    //    dp[(i+2+dist)%n][left-1][bad] += q*(ways+ (dist < (left+bad-1)%n));
                    //    ans[(i+2+dist)%n] += q*(ways+ (dist < (left+bad-1)%n));
                    //}
                }
            }
        }
    }
    for (auto x : ans) cout << x << " ";
    cout << endl;
}

int32_t main() {_
    for (int i = 1; i <= 10023; ++i) inv[i] = mint(1)/i;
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
