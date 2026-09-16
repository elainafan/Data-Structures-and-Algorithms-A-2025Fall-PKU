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
    ll n, x, y;
    cin >> n;
    vl a(n);
    vvl ma(n), ma2(n), ma3(n);
    rep(i, 0, n - 1) cin >> a[i], a[i] %= 2;
    vl cnt(n);
    rep(i, 1, n - 1) {
        cin >> x >> y;
        x--, y--;
        cnt[y] += a[x], cnt[x] += a[y];
        if (a[x] && a[y]) ma[x].push_back(y), ma[y].push_back(x);
        if (a[x] && !a[y]) ma2[x].push_back(y), ma3[y].push_back(x);
        if (!a[x] && a[y]) ma2[y].push_back(x), ma3[x].push_back(y);
    }
    rep(i, 0, n - 1) {
        if (!a[i] && !cnt[i]) {
            cout << "NO" << endl;
            return;
        }
    }
    vl res;
    vl siz(n), deg(n), one(n, -1), fcnt(n);
    vector<bool> vis(n, false), vis2(n, false);
    vvl ma4(n);
    auto dfs = [&](this auto&& dfs, int x, int pa) -> void {
        vis[x] = true;
        ll tem = 1;
        for (auto& p : ma[x]) {
            if (p == pa) continue;
            dfs(p, x);
            tem += siz[p];
            if (siz[p] % 2) {
                ma4[x].push_back(p);
                deg[p]++;
            } else {
                ma4[p].push_back(x);
                deg[x]++;
            }
        }
        siz[x] = tem;
        return;
    };
    rep(i, 0, n - 1) {
        if (a[i] && !vis[i]) {
            dfs(i, -1);
            if (siz[i] % 2 == 0) {
                cout << "NO" << endl;
                return;
            }
        }
    }
    rep(i, 0, n - 1) {
        if (!a[i] && cnt[i] == 1) {
            one[i] = ma3[i][0], fcnt[one[i]]++;
        }
    }
    priority_queue<ll, vector<ll>, greater<>> q;
    rep(i, 0, n - 1) {
        if (!a[i] && cnt[i] % 2)
            q.push(i);
        else if (a[i] && !deg[i] && !fcnt[i])
            q.push(i);
    }
    while (!q.empty()) {
        auto node = q.top();
        q.pop();
        if (vis2[node]) continue;
        if ((!a[node] && !(cnt[node] % 2))) continue;
        if (a[node] && (deg[node] || fcnt[node])) continue;
        vis2[node] = true, res.push_back(node);
        if (a[node]) {
            for (auto& p : ma4[node]) {
                if (vis2[p]) continue;
                if (--deg[p] == 0 && !fcnt[p]) q.push(p);
            }
            for (auto& p : ma2[node]) {
                if (vis2[p]) continue;
                cnt[p]--;
                if (cnt[p] == 1) {
                    for (auto& q : ma3[p]) {
                        if (!vis2[q]) {
                            one[p] = q;
                            break;
                        }
                    }
                    fcnt[one[p]]++;
                }
                if (cnt[p] % 2) q.push(p);
            }
        } else {
            if (cnt[node] == 1) {
                fcnt[one[node]]--;
                if (!vis2[one[node]] && !deg[one[node]] && !fcnt[one[node]]) q.push(one[node]);
            }
        }
    }
    cout << (sz(res) == n ? "YES" : "NO") << endl;
    if (sz(res) == n) rep(i, 0, n - 1) cout << res[i] + 1 << ' ';
    cout << endl;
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
