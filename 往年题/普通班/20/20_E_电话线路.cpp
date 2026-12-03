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
    ll n, m, k, x, y, z;
    cin >> n >> m >> k;
    vector<vector<pll>> ma(n);
    rep(i, 0, m - 1) {
        cin >> x >> y >> z;
        x--, y--;
        ma[x].emplace_back(y, z);
        ma[y].emplace_back(x, z);
    }
    ll l = 0, r = INF, ans = INF, mid;
    auto check = [&](ll mid) -> bool {
        vl dis(n, INF);
        dis[0] = 0;
        priority_queue<pll, vector<pll>, greater<>> q;
        q.emplace(0, 0);
        while (!q.empty()) {
            auto [dis_x, x] = q.top();
            q.pop();
            if (dis_x != dis[x]) continue;
            for (auto& [y, z] : ma[x]) {
                if (dis[y] > dis[x] + (z > mid)) {
                    dis[y] = dis[x] + (z > mid);
                    q.emplace(dis[y], y);
                }
            }
        }
        return dis[n - 1] <= k;
    };
    while (l <= r) {
        mid = (l + r) / 2;
        if (check(mid)) {
            ans = mid;
            r = mid - 1;
        } else
            l = mid + 1;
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
