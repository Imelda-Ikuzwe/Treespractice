#include <bits/stdc++.h>
using namespace std;

struct Wormhole {
    int a, b, w;
};

int n, m;
vector<int> p;
vector<Wormhole> wormholes;
vector<vector<int>> adj;
vector<int> comp;

void dfs(int u, int cid) {
    comp[u] = cid;
    for (int v : adj[u]) {
        if (comp[v] == 0) {
            dfs(v, cid);
        }
    }
}

bool can_sort(int min_w) {
    adj.assign(n + 1, {});
    for (const auto& wh : wormholes) {
        if (wh.w >= min_w) {
            adj[wh.a].push_back(wh.b);
            adj[wh.b].push_back(wh.a);
        }
    }

    comp.assign(n + 1, 0);
    int cid = 0;
    for (int i = 1; i <= n; i++) {
        if (comp[i] == 0) {
            dfs(i, ++cid);
        }
    }

    for (int i = 1; i <= n; i++) {
        if (comp[i] != comp[p[i]]) {
            return false;
        }
    }
    return true;
}

int main() {
    ifstream fin("wormsort.in");
    ofstream fout("wormsort.out");

    fin >> n >> m;
    p.resize(n + 1);
    bool sorted = true;
    for (int i = 1; i <= n; i++) {
        fin >> p[i];
        if (p[i] != i) sorted = false;
    }

    if (sorted) {
        fout << -1 << "\n";
        return 0;
    }

    wormholes.resize(m);
    int max_w = 0;
    for (int i = 0; i < m; i++) {
        fin >> wormholes[i].a >> wormholes[i].b >> wormholes[i].w;
        max_w = max(max_w, wormholes[i].w);
    }

    int lo = 1, hi = max_w, ans = 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (can_sort(mid)) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }

    fout << ans << "\n";
    return 0;
}
