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
using ull = unsigned long long;
ull splitmix64(ull x) {
    x += 0x9e3779b97f4a7c15;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
    x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
    return x ^ (x >> 31);
}
template <typename T = long long>
class Tree {
    vector<T> tree;

public:
    // 构造函数：初始化大小为 n 的树状数组，初始所有元素值为 val（外部表现为 0-based）
    Tree(int n, T val = 0) : tree(n + 1) {
        for (int i = 1; i <= n; i++) {
            tree[i] += val;
            int nxt = i + (i & -i);
            if (nxt <= n) {
                tree[nxt] += tree[i];
            }
        }
    }

    // 构造函数：使用给定的 vector 在 O(N) 时间内快速初始化建树
    Tree(const vector<T>& data) {
        int n = data.size();
        tree.resize(n + 1);
        for (int i = 1; i <= n; i++) {
            tree[i] += data[i - 1];  // data是 0-based
            int nxt = i + (i & -i);
            if (nxt <= n) {
                tree[nxt] += tree[i];
            }
        }
    }

    // 单点修改：将 0-based 下标 i 处的元素增加 val
    void add(int i, T val = 1) {
        for (++i; i < tree.size(); i += i & (-i)) {
            tree[i] += val;
        }
    }

    // 前缀求和：计算 0-based 下标区间 [0, i] 内的所有元素之和
    T pre(int i) const {
        T res = 0;
        for (++i; i > 0; i &= i - 1) {
            res += tree[i];
        }
        return res;
    }

    // 区间求和：计算 0-based 下标区间 [l, r] 内的所有元素之和
    T query(int l, int r) const {
        if (r < l) {
            return 0;
        }
        return pre(r) - pre(l - 1);  // 当 l=0 时, pre(-1) 会合理地返回 0
    }

    // 树上二分查找：返回满足前缀和 >= val 的最小 0-based 下标
    int lower_bound(T val) const {
        int w = bit_width(tree.size() - 1);
        int res = 0;
        T s = 0;
        for (int i = w - 1; i >= 0; i--) {
            int nxt = res + (1 << i);
            if (nxt < tree.size() && tree[nxt] + s < val) {
                res += (1 << i);
                s += tree[nxt];
            }
        }
        return res;  // 返回 0-based 下标：内部 1-based 下标为 res + 1，因此 0-based 为 res
    }
};
class UnionFind {
    vector<int> fa;
    vector<int> siz;  // 集合大小
public:
    int cc;  // 连通块个数
    UnionFind(int n) : fa(n), siz(n, 1), cc(n) { ranges::iota(fa, 0); }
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
    ll n;
    cin >> n;
    vl a(2 * n - 2);
    rep(i, 1, 2 * n - 3) cin >> a[i];
    vector<pll> ma;
    rep(i, 1, 2 * n - 3) ma.emplace_back(a[i], i);
    sort(all(ma), [&](const pll& x, const pll& y) { return x.first < y.first; });
    ull base = splitmix64(rng()) | 1;
    vector<ull> pw(n + 1), val(n + 1);
    pw[0] = 1;
    rep(i, 1, n) pw[i] = pw[i - 1] * base;
    rep(i, 0, n - 1) val[i] = splitmix64(i + rng());
    UnionFind uf(n);
    vvl groups(n);
    vector<ull> reg(n), inv(n);
    rep(i, 0, n - 1) {
        groups[i].push_back(i);
        reg[i] = val[i] * pw[i], inv[i] = val[i] * pw[n - 1 - i];
    }
    Tree<ull> bit1(reg), bit2(inv);
    ll ans = 0;
    for (auto& [z, sum] : ma) {
        if (uf.cc == 1) break;
        ll cur = max(0LL, sum - n + 1);
        while (cur <= (sum - 1) / 2) {
            ll l = cur, r = (sum - 1) / 2, mid, ans2 = (sum - 1) / 2 + 1;
            auto check = [&](ll mid) -> bool {
                auto left = bit1.query(cur, mid), right = bit2.query(sum - mid, sum - cur);
                if (cur < n - 1 - (sum - cur))
                    left *= pw[n - 1 - (sum - cur) - cur];
                else
                    right *= pw[cur - (n - 1 - (sum - cur))];
                return left != right;
            };
            while (l <= r) {
                mid = (l + r) / 2;
                if (check(mid)) {
                    ans2 = mid;
                    r = mid - 1;
                } else
                    l = mid + 1;
            }
            if (ans2 == (sum - 1) / 2 + 1) break;
            ll x = uf.get(ans2), y = uf.get(sum - ans2);
            if (uf.get_size(x) > uf.get_size(y)) swap(x, y);
            uf.merge(x, y);
            for (auto& p : groups[x]) {
                bit1.add(p, (val[y] - val[x]) * pw[p]), bit2.add(p, (val[y] - val[x]) * pw[n - 1 - p]);
                groups[y].push_back(p);
            }
            groups[x].clear();
            ans += z;
            cur = ans2 + 1;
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
