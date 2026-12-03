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
class UnionFind {
    vector<int> fa;
    vector<int> siz;  // 集合大小
public:
    int cc;  // 连通块个数
    UnionFind(int n) : fa(n), siz(n, 1), cc(n) { iota(all(fa), 0); }
    int get(int x) {
        if (fa[x] != x) fa[x] = get(fa[x]);
        return fa[x];
    }
    bool is_same(int x, int y) { return get(x) == get(y); }
    bool merge(int from, int to) {
        int x = get(from), y = get(to);
        if (x == y) return false;
        fa[x] = y;
        siz[y] += siz[x];
        cc--;
        return true;
    }
    int get_size(int x) {  // 查询x所在集合大小
        return siz[get(x)];
    }
};
void solve() {
    ll n, k, op, x, y;
    cin >> n >> k;
    UnionFind uf(3 * n);
    ll ans = 0;
    rep(i, 0, k - 1) {
        cin >> op >> x >> y;
        x--, y--;
        if (x >= n || y >= n) {
            ans++;
            continue;
        }
        if (op == 1) {
            if (uf.is_same(x + n, y) || uf.is_same(x + 2 * n, y)) {
                ans++;
                continue;
            }
            uf.merge(x, y), uf.merge(x + n, y + n), uf.merge(x + 2 * n, y + 2 * n);
        } else {
            if (x == y) {
                ans++;
                continue;
            }
            if (uf.is_same(x, y) || uf.is_same(x + 2 * n, y)) {
                ans++;
                continue;
            }
            uf.merge(x + n, y), uf.merge(x, y + 2 * n), uf.merge(x + 2 * n, y + n);
        }
    }
    cout << ans << endl;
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
