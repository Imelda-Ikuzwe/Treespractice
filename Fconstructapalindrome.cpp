#include <bits/stdc++.h>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<vector<int>>> adj(n + 1, vector<vector<int>>(26));
    vector<vector<bool>> has_edge(n + 1, vector<bool>(n + 1, false));

    for (int i = 0; i < m; i++) {
        int a, b;
        char c;
        cin >> a >> b >> c;
        int ch = c - 'a';
        adj[a][ch].push_back(b);
        adj[b][ch].push_back(a);
        has_edge[a][b] = true;
        has_edge[b][a] = true;
    }

    vector<vector<int>> dist(n + 1, vector<int>(n + 1, -1));
    queue<pair<int, int>> q;

    dist[1][n] = 0;
    q.push({1, n});

    int ans = 1e9;

    while (!q.empty()) {
        auto [u, v] = q.front();
        q.pop();

        int d = dist[u][v];

        if (u == v) {
            ans = min(ans, 2 * d);
            continue;
        }
        if (has_edge[u][v]) {
            ans = min(ans, 2 * d + 1);
            continue;
        }

        for (int ch = 0; ch < 26; ch++) {
            for (int nu : adj[u][ch]) {
                for (int nv : adj[v][ch]) {
                    if (dist[nu][nv] == -1) {
                        dist[nu][nv] = d + 1;
                        q.push({nu, nv});
                    }
                }
            }
        }
    }

    if (ans == 1e9) {
        cout << -1 << "\n";
    } else {
        cout << ans << "\n";
    }

    return 0;
}
