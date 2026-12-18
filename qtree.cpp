#include <bits/stdc++.h>
using namespace std;

/* Approach: Heavy-light decomposition con segment tree. 
 Se hace un heavy-light decomposition del árbol y se 
 construye un único segment tree sobre el arreglo de todos los nodos.
*/

const int N = 1e5 + 10;

int n, t[4 * N];
int base_arr[N];

void build(int a[], int v, int tl, int tr) {
    if (tr - tl == 1) {
        t[v] = a[tl];
    } else {
        int tm = (tl + tr) / 2;
        build(a, v * 2, tl, tm);
        build(a, v * 2 + 1, tm, tr);
        t[v] = max(t[v * 2], t[v * 2 + 1]);
    }
}
int query_segtree(int v, int tl, int tr, int l, int r) {
    if (r <= tl || tr <= l) return 0;
    if (l <= tl && tr <= r) return t[v];
    int tm = (tl + tr) / 2;
    return max(query_segtree(v * 2, tl, tm, l, r),
               query_segtree(v * 2 + 1, tm, tr, l, r));
}

void update(int v, int tl, int tr, int pos, int new_val) {
    if (tr - tl == 1) {
        t[v] = new_val;
    } else {
        int tm = (tl + tr) / 2;
        if (pos < tm)
            update(v * 2, tl, tm, pos, new_val);
        else
            update(v * 2 + 1, tm, tr, pos, new_val);
        t[v] = max(t[v * 2], t[v * 2 + 1]);
    }
}

vector<int> parent, depth, heavy, head, pos;
int cur_pos;

vector<int> edge_node, edge_w, val_node;

int dfs(int v, vector<vector<pair<int, int>>> const& adj) {
    int size = 1;
    int max_c_size = 0;
    for (auto [c, id] : adj[v]) {
        if (c != parent[v]) {
            parent[c] = v, depth[c] = depth[v] + 1;
            edge_node[id] = c;
            val_node[c] = edge_w[id];
            int c_size = dfs(c, adj);
            size += c_size;
            if (c_size > max_c_size)
                max_c_size = c_size, heavy[v] = c;
        }
    }
    return size;
}

void decompose(int v, int h, vector<vector<pair<int, int>>> const& adj) {
    head[v] = h, pos[v] = cur_pos++;
    if (heavy[v] != -1)
        decompose(heavy[v], h, adj);
    for (auto [c, id] : adj[v]) {
        if (c != parent[v] && c != heavy[v])
            decompose(c, c, adj);
    }
}

void init(vector<vector<pair<int, int>>> const& adj) {
    int size = adj.size();
    parent = vector<int>(size, -1);
    depth = vector<int>(size, 0);
    heavy = vector<int>(size, -1);
    head = vector<int>(size);
    pos = vector<int>(size);
    cur_pos = 0;

    dfs(0, adj);
    decompose(0, 0, adj);
}

int query(int a, int b) {
    int res = 0;
    for (; head[a] != head[b]; b = parent[head[b]]) {
        if (depth[head[a]] > depth[head[b]])
            swap(a, b);
        res = max(res, query_segtree(1, 0, n, pos[head[b]], pos[b] + 1));
    }
    if (depth[a] > depth[b])
        swap(a, b);
    if (a != b)
        res = max(res, query_segtree(1, 0, n, pos[a] + 1, pos[b] + 1));
    return res;
}

void solve() {
  cin >> n;

  vector<vector<pair<int, int>>> adj(n);
  edge_node.assign(n, 0);
  edge_w.assign(n, 0);
  val_node.assign(n, 0);

  for (int i = 1; i <= n - 1; ++i)
  {
    int u, v, w;
    cin >> u >> v >> w;
    u--;
    v--;
    edge_w[i] = w;
    adj[u].push_back({v, i});
    adj[v].push_back({u, i});
  }

    init(adj);

    base_arr[0] = 0;
    for (int v = 1; v < n; ++v)
        base_arr[pos[v]] = val_node[v];

    build(base_arr, 1, 0, n);

    string op;
    while (cin >> op && op != "DONE") {
        if (op == "CHANGE") {
            int i, ti;
            cin >> i >> ti;
            update(1, 0, n, pos[edge_node[i]], ti);
        } else {
            int a, b;
            cin >> a >> b;
            a--; b--;
            cout << query(a, b) << '\n';
        }
    }
}

int main() {
    int t;
    cin >> t;
    for (int i = 0; i < t; i++) {
        solve();
    }
    return 0;
}