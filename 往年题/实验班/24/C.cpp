// 通通 哐成蜜柑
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
    ll n, q, x, y, z;
    cin >> n >> q;
    vvl ma(n, vl(n));
    rep(i, 0, n - 1) { rep(j, 0, n - 1) cin >> ma[i][j]; }
    vvl dp(n, vl(n, INF));
    rep(i, 0, n - 1) { rep(j, 0, n - 1) dp[i][j] = ma[i][j]; }
    vector<vvl> res(n, vvl(n, vl(n)));
    auto dfs = [&](this auto&& dfs, int l, int r) -> void {
        if (l == r) {
            res[l] = dp;
            return;
        }
        ll mid = (l + r) / 2;
        auto ndp = dp;
        rep(i, mid + 1, r) {
            rep(j, 0, n - 1) {
                if (dp[j][i] == INF) continue;
                rep(v, 0, n - 1) {
                    if (dp[i][v] == INF) continue;
                    dp[j][v] = min(dp[j][i] + dp[i][v], dp[j][v]);
                }
            }
        }
        dfs(l, mid);
        dp = ndp;
        rep(i, l, mid) {
            rep(j, 0, n - 1) {
                if (dp[j][i] == INF) continue;
                rep(v, 0, n - 1) {
                    if (dp[i][v] == INF) continue;
                    dp[j][v] = min(dp[j][i] + dp[i][v], dp[j][v]);
                }
            }
        }
        dfs(mid + 1, r);
        return;
    };
    dfs(0, n - 1);
    rep(_, 0, q - 1) {
        cin >> x >> y >> z;
        x--, y--, z--;
        cout << res[z][x][y] << endl;
    }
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
