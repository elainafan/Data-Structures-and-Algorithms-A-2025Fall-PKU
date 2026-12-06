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
void solve() {
    ll n;
    cin >> n;
    vector<pll> ma(n);
    rep(i, 0, n - 1) cin >> ma[i].first;
    rep(i, 0, n - 1) cin >> ma[i].second;
    sort(all(ma), [&](const pll& x, const pll& y) { return x.first < y.first; });
    vl sorted1, sorted2;
    ll tot = 0, cur = 0;
    rep(i, 0, n - 1) {
        tot += i * ma[i].first - cur;
        cur += ma[i].first;
    }
    ll tot2 = 0;
    sort(all(ma), [&](const pll& x, const pll& y) { return x.first - x.second < y.first - y.second; });
    rep(i, 0, n - 1) sorted1.push_back(ma[i].second);
    ranges::sort(sorted1);
    sorted1.erase(unique(all(sorted1)), sorted1.end());
    ll m1 = sz(sorted1);
    Tree<ll> cnt1(m1), sum1(m1);
    rep(i, 0, n - 1) {
        auto pos = ranges::lower_bound(sorted1, ma[i].second) - sorted1.begin();
        ll cnt = cnt1.query(0, pos), sum = sum1.query(0, pos);
        tot2 += cnt * (ma[i].first - ma[i].second) - sum;
        cnt1.add(pos, 1), sum1.add(pos, ma[i].first - ma[i].second);
    }
    sort(all(ma), [&](const pll& x, const pll& y) { return x.first + x.second < y.first + y.second; });
    Tree<ll> cnt2(m1), sum2(m1);
    rep(i, 0, n - 1) {
        auto pos = ranges::lower_bound(sorted1, ma[i].second) - sorted1.begin();
        ll cnt = cnt2.query(pos + 1, m1 - 1), sum = sum2.query(pos + 1, m1 - 1);
        tot2 += cnt * (ma[i].first + ma[i].second) - sum;
        cnt2.add(pos, 1), sum2.add(pos, ma[i].first + ma[i].second);
    }
    cout << 2 * (tot - tot2) << endl;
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
