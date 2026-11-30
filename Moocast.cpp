#include <bits/stdc++.h>

using namespace std;

int n;
vector<long long> x, y, p;
vector<vector<int>> adj;
vector<bool> visited;

int dfs(int u) {
    visited[u] = true;
    int count = 1;
    for (int v : adj[u]) {
        if (!visited[v]) {
            count += dfs(v);
        }
    }
    return count;
}

int main() {
    ifstream fin("moocast.in");
    ofstream fout("moocast.out");

    fin >> n;
    x.resize(n);
    y.resize(n);
    p.resize(n);

    for (int i = 0; i < n; i++) {
        fin >> x[i] >> y[i] >> p[i];
    }

    adj.assign(n, {});
    for (int i = 0; i < n; i++) {
        long long p_sq = p[i] * p[i];
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            long long dx = x[i] - x[j];
            long long dy = y[i] - y[j];
            if (dx * dx + dy * dy <= p_sq) {
                adj[i].push_back(j);
            }
        }
    }

    int max_reached = 0;
    for (int i = 0; i < n; i++) {
        visited.assign(n, false);
        max_reached = max(max_reached, dfs(i));
    }

    fout << max_reached << "\n";
    return 0;
}
