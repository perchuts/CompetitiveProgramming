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

mt19937 rng(69);

int rnd(int l, int r) {
    uniform_int_distribution<int> uid(l, r);
    return uid(rng);
}

vector<int> solve(int n, vector<int> a) {
    // uma condicao necessaria e suficiente é que o conjunto das posicoes escolhidas é igual ao conjunto dos valores escritos nas posicoes n escolhidas
    // nao escolho u -> preciso escolher a[u]
    // entao nao escolher a[u] implica em escolher u
    // quero bicolorir o grafo, de forma que nao exista aresta entre vertices brancos
    // isso soh garante que o set de valores nao escolhidos ta contido no set de posicoes escolhidas!!
    // pra uma posicao i ser escolhida, eu preciso que: alguma outra posicao j cujo a[j] = i seja nao escolhida.
    // vertices brancos, pretos
    // nao tem aresta de brancos para brancos (se eu nao escolho x, entao eu escolho a[x])
    // todo preto recebe aresta de algum branco (se eu escolho x, mas tambem escolho todos os i cujo a[i] = x, eu fiz o L)
    // grafo funcional ai
    // x -> a[x]
    //
    // 1 -> 3
    // 2 -> 4
    // 3 -> 2
    vector<int> deg(n), color(n, -1);
    vector<vector<int>> g(n);
    for (int i = 0; i < n; ++i) g[a[i]].pb(i), deg[a[i]]++;
    queue<int> q;
    for (int i = 0; i < n; ++i) if (deg[i] == 0) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        int tem = 0;
        for (auto v : g[u]) tem |= color[v] == 0;
        color[u] = tem;
        deg[a[u]]--;
        if (deg[a[u]] == 0) q.push(a[u]);
    }
    bool ok = 1;
    for (int i = 0; i < n; ++i) {
        if (color[i] != -1) continue;
        vector<int> cyc;
        int cur = i;
        do {
            cyc.pb(cur), cur = a[cur];
         } while (cur != i);
        int pos = 0, tem = -1;
        for (auto c : cyc) {
            for (auto u : g[c]) if (color[u] == 0) color[c] = 1, tem = pos;
            pos++;
        }
        if (tem != -1) {
            int tipo = 0;
            for (int jj = 0; jj < sz(cyc); ++jj) {
                int j = (tem + jj) % sz(cyc);
                if (color[cyc[j]] == 1) tipo = 0;
                else color[cyc[j]] = tipo, tipo ^= 1;
            }
            continue;
        }
        if (sz(cyc) & 1) { ok = false; break; }
        for (int j = 0; j < sz(cyc); ++j) color[cyc[j]] = j & 1;
    }
    if (!ok) return {};
    vector<int> ans;
    for (int i = 0; i < n; ++i) if (color[i] == 0) ans.pb(a[i]);
    return ans;
}

int32_t main() {_
#ifndef gato
    int n; cin >> n;
    vector<int> a(n);
    for (auto& x : a) cin >> x, --x;
    auto ans = solve(n, a);
    if (ans.empty()) {
        cout << -1 << endl;
        return 0;
    }
    cout << sz(ans) << endl;
    for (auto x : ans) cout << x+1 << " ";
    cout << endl;
#else
    int t = 1;
    while (true) {
        int n = rnd(1, 5);
        vector<int> a(n);
        for (auto& x : a) x = rnd(0, n-1);
        auto ans = solve(n, a);
        if (ans.empty()) continue;
        vector<int> mark(n);
        for (auto& x : ans) mark[x] = 1;
        int j = 0, ok = 1;
        for (int i = 0; i < n; ++i) {
            if (!mark[i]) {
                ok &= (j < sz(ans) and ans[j++] == a[i]);
            }
        }
        if (!ok) {
            cout << "Wrong answer on test " << t << endl;
            cout << n << endl;
            for (auto x : a) cout << x+1 << " ";
            cout << endl;
            cout << "ans: ";
            for (auto x : ans) cout << x+1 << " ";
            cout << endl;
            exit(0);
        }
        cout << "Accepted on test " << t++ << endl;
    }
#endif
}
