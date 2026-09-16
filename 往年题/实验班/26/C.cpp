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
void solve() {
    ll n, m, k, x, y, z;
    cin >> n >> m >> k;
    vl a(n);
    rep(i, 0, n - 1) cin >> a[i];
    vector<vector<pll>> ma(n + k);
    rep(_, 0, m - 1) {
        cin >> x >> y >> z;
        ma[x - 1].emplace_back(y - 1, z);
        ma[y - 1].emplace_back(x - 1, z);
    }
    rep(i, 0, k - 1) {
        cin >> x;
        rep(j, 0, x - 1) {
            cin >> y, y--;
            ma[y].emplace_back(n + i, 0);
            ma[n + i].emplace_back(y, 0);
        }
    }
    vvl dis(n + k, vl(4, LLONG_MAX / 3));
    priority_queue<trl, vector<trl>, greater<>> q;
    rep(i, 0, 3) {
        ll d = a[0];
        if (i & 1) d -= a[0];
        if (i & 2) d += a[0];
        dis[0][i] = d, q.emplace(d, 0, i);
    }
    while (!q.empty()) {
        auto [dis_x, x, op] = q.top();
        q.pop();
        if (dis_x != dis[x][op]) continue;
        for (auto& [y, z] : ma[x]) {
            if (y >= n) {
                if (dis[y][op] > dis_x + z) {
                    dis[y][op] = dis_x + z;
                    q.emplace(dis_x + z, y, op);
                }
                continue;
            }
            rep(i, 0, 3) {
                if (op & i) continue;
                ll dis_y = dis_x + a[y] + z;
                if (i & 1) dis_y -= a[y];
                if (i & 2) dis_y += a[y];
                if (dis[y][op | i] > dis_y) {
                    dis[y][op | i] = dis_y;
                    q.emplace(dis_y, y, op | i);
                }
            }
        }
    }
    cout << dis[n - 1][3] << endl;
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
