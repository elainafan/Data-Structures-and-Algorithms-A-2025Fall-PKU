#include <bits/stdc++.h>
#define ll long long
#define rep(i, x, y) for (ll i = x; i <= y; i++)
#define frep(i, x, y) for (ll i = x; i >= y; i--)
#define all(x) (x).begin(), (x).end()
#define all2(x) (x).rbegin(), (x).rend()
#define sz(a) (int)a.size()
#define pll pair<ll, ll>
#define trl tuple<ll, ll, ll>
#define vi vector<int>
#define vl vector<ll>
#define vvl vector<vector<ll>>
using namespace std;
using i128 = __int128_t;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
constexpr ll INF = LLONG_MAX / 3;
constexpr ll MOD = 998244353;
void solve() {
    ll n, m, a, b;
    cin >> n >> m >> a >> b;
    vector<array<ll, 4>> edges(m);
    rep(i, 0, m - 1) {
        cin >> edges[i][0] >> edges[i][1] >> edges[i][2] >> edges[i][3];
        edges[i][0]--, edges[i][1]--;
    }
    sort(all(edges), [&](const array<ll, 4>& x, const array<ll, 4>& y) { return x[2] < y[2]; });
    vector<vector<pll>> ma(n);
    ll cnt = 0, ans = INF;
    ll l = 0;
    while (l <= m - 1) {
        ll r = l;
        while (r <= m - 1 && edges[r][2] == edges[l][2]) r++;
        rep(i, l, r - 1) {
            auto u = edges[i][0], v = edges[i][1];
            if (u == v) continue;
            vector<bool> vis(n, false);
            vl path;
            auto dfs = [&](auto&& self, ll x) -> bool {
                if (x == v) return true;
                for (auto& [p, id] : ma[x]) {
                    if (!vis[p]) {
                        vis[p] = true;
                        if (self(self, p)) {
                            path.push_back(id);
                            return true;
                        }
                    }
                }
                return false;
            };
            vis[u] = true;
            if (!dfs(dfs, u)) {
                ma[u].emplace_back(v, i);
                ma[v].emplace_back(u, i);
                cnt++;
            } else {
                ll idx = -1;
                ll m1 = sz(path);
                rep(j, 0, m1 - 1) {
                    if (idx == -1 || edges[path[j]][3] > edges[idx][3]) idx = path[j];
                }
                if (edges[idx][3] > edges[i][3]) {
                    for (auto it = ma[edges[idx][0]].begin(); it != ma[edges[idx][0]].end(); it++) {
                        if (it->second == idx) {
                            ma[edges[idx][0]].erase(it);
                            break;
                        }
                    }
                    for (auto it = ma[edges[idx][1]].begin(); it != ma[edges[idx][1]].end(); it++) {
                        if (it->second == idx) {
                            ma[edges[idx][1]].erase(it);
                            break;
                        }
                    }
                    ma[u].emplace_back(v, i);
                    ma[v].emplace_back(u, i);
                }
            }
        }
        if (cnt == n - 1) {
            ll mx = 0;
            rep(i, 0, n - 1) {
                for (auto& [j, id] : ma[i]) {
                    if (i < j) mx = max(mx, edges[id][3]);
                }
            }
            ans = min(ans, a * edges[l][2] + b * mx);
        }
        l = r;
    }
    cout << (ans == INF ? -1 : ans) << endl;
    return;
}
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    // int t;
    // cin >> t;
    // while (t--) {
    solve();
    //}
    return 0;
}
