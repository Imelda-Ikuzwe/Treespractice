#include <bits/stdc++.h>

using namespace std;
 
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
 
    int n, m;
    if (!(cin >> n >> m)) return 0;
 
    vector<string> grid(n);
    pair<int, int> start, end;
 
    for (int i = 0; i < n; ++i) {
        cin >> grid[i];
        for (int j = 0; j < m; ++j) {
            if (grid[i][j] == 'A') {
                start = {i, j};
            } else if (grid[i][j] == 'B') {
                end = {i, j};
            }
        }
    }
 
    vector<vector<char>> parentDir(n, vector<char>(m, '\0'));
    queue<pair<int, int>> q;
 
    q.push(start);
    parentDir[start.first][start.second] = 'S';
 
    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};
    char dirChar[] = {'U', 'D', 'L', 'R'};
 
    bool found = false;
 
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
 
        if (r == end.first && c == end.second) {
            found = true;
            break;
        }
 
        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];
 
            if (nr >= 0 && nr < n && nc >= 0 && nc < m &&
                grid[nr][nc] != '#' && parentDir[nr][nc] == '\0') {
                parentDir[nr][nc] = dirChar[i];
                q.push({nr, nc});
            }
        }
    }
 
    if (!found) {
        cout << "NO\n";
    } else {
        cout << "YES\n";
        
        string path = "";
        int r = end.first;
        int c = end.second;
 
        while (r != start.first || c != start.second) {
            char move = parentDir[r][c];
            path += move;
 
            if (move == 'U') r++;
            else if (move == 'D') r--;
            else if (move == 'L') c++;
            else if (move == 'R') c--;
        }
 
        reverse(path.begin(), path.end());
 
        cout << path.length() << "\n";
        cout << path << "\n";
    }
 
    return 0;
}