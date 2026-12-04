
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;

const ll M1 = 1e9 + 7;
const ll M2 = 998244353;

struct SegTree {
    int n;
    vector<ll> a, seg, pre, suf, sum;

    SegTree(vector<ll>& A) {
        n = A.size();
        a = A;
        sum.assign(4 * n, 0);
        seg.assign(4 * n, 0);
        suf.assign(4 * n, 0);
        pre.assign(4 * n, 0);
        build(0, 0, n - 1);
    }

    void change(int i) {
        sum[i] = sum[2 * i + 1] + sum[2 * i + 2];

        seg[i] = max({
            seg[2 * i + 1],
            seg[2 * i + 2],
            suf[2 * i + 1] + pre[2 * i + 2]
        });

        pre[i] = max({
            pre[2 * i + 1],
            pre[2 * i + 1] + sum[2 * i + 2]
        });

        suf[i] = max({
            suf[2 * i + 2],
            suf[2 * i + 2] + sum[2 * i + 1]
        });
    }

    void build(int i, int l, int r) {
        if (l == r) {
            sum[i] = a[l];
            seg[i] = a[l];
            suf[i] = a[l];
            pre[i] = a[l];
            return;
        }

        int mid = l + (r - l) / 2;

        build(2 * i + 1, l, mid);
        build(2 * i + 2, mid + 1, r);
        change(i);
    }

    void update(int i, int l, int r, int idx, int val) {
        if (l == r) {
            sum[i] = val;
            seg[i] = val;
            suf[i] = val;
            pre[i] = val;
            return;
        }

        int mid = l + (r - l) / 2;

        if (idx <= mid)
            update(2 * i + 1, l, mid, idx, val);
        else
            update(2 * i + 2, mid + 1, r, idx, val);

        change(i);
    }

    ll query(int i, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return seg[i];

        if (l > qr || r < ql) return 0;

        int mid = l + (r - l) / 2;

        ll lft = query(2 * i + 1, l, mid, ql, qr);
        ll rit = query(2 * i + 2, mid + 1, r, ql, qr);

        return lft + rit;
    }
};

void solve() {
    int n, m;
    cin >> n >> m;

    vector<ll> a(n);
    for (ll &x : a) cin >> x;

    SegTree sg(a);

    for (int i = 0; i < m; i++) {
        int idx, val;
        cin >> idx >> val;

        idx--;

        sg.update(0, 0, n - 1, idx, val);

        cout << max(0LL, sg.query(0, 0, n - 1, 0, n - 1)) << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int testcases = 1;
    // cin >> testcases;

    for (int i = 1; i <= testcases; i++) {
        solve();
    }

    return 0;
}
