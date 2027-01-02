#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

int n, m;
int result = INT_MAX;
vector<vector<int>> grid;
vector<vector<bool>> visited;
vector<vector<int>> dist;
vector<pair<int, int>> virus;
vector<pair<int, int>> selected;
queue<pair<int, int>> q;
int dx[4] = {0, 0, 1, -1};
int dy[4] = {1, -1, 0, 0};

void bfs() {
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        visited[x][y] = true;

        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (nx >= 0 && ny >= 0 && nx < n && ny < n && visited[nx][ny] == false && grid[nx][ny] != 1) {
                dist[nx][ny] = dist[x][y] + 1;
                visited[nx][ny] = true;
                q.push({nx, ny});
            }

        }
    }

}

int calc() {
    int temp = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == 1) continue; 
            if (!visited[i][j]) return INT_MAX;
            temp = max(temp, dist[i][j]);
        }
    }
    return temp;


}

void solve(int cnt, int idx) {

    if (cnt == m) {
        dist.assign(n, vector<int>(n, 0));
        visited.assign(n, vector<bool>(n, false));
        for (auto[a, b] : selected) {
            q.push({a, b});
            dist[a][b] = 0;
            visited[a][b] = true;
        }

        bfs();
/*
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cout << dist[i][j] << " ";
            }
            cout << "\n";
        }
        */

        result = min(result, calc());
        return;

    }

    if (virus.size() - idx < m - cnt) return;

    selected.push_back(virus[idx]);
    solve(cnt + 1, idx + 1);
    selected.pop_back();
    solve(cnt, idx + 1);
}

int main() {
    cin >> n >> m;
    grid.resize(n, vector<int>(n));
    dist.resize(n, vector<int>(n));
    visited.resize(n, vector<bool>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
            if (grid[i][j] == 2) virus.push_back({i, j});
        }
    }
    solve(0, 0);

    if (result == INT_MAX) cout << -1;

    else cout << result;
}