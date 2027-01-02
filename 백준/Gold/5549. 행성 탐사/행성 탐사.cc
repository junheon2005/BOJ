#include <iostream>
#include <vector>
using namespace std;

int main() {

    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    int m, n, k;
    cin >> m >> n >> k;

    vector<vector<char>> v(m, vector<char>(n));
    vector<vector<int>> arrj(m, vector<int>(n, 0));
    vector<vector<int>> arro(m, vector<int>(n, 0));
    vector<vector<int>> arri(m, vector<int>(n, 0));
    vector<vector<int>> sumj(m + 1, vector<int>(n + 1, 0));
    vector<vector<int>> sumo(m + 1, vector<int>(n + 1, 0));
    vector<vector<int>> sumi(m + 1, vector<int>(n + 1, 0));

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> v[i][j];
            if (v[i][j] == 'J') arrj[i][j] = 1;
            else if (v[i][j] == 'O') arro[i][j] = 1;
            else arri[i][j] = 1;
        }
    }
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            sumi[i][j] = arri[i - 1][j - 1] + sumi[i - 1][j] + sumi[i][j - 1] - sumi[i - 1][j - 1];
            sumj[i][j] = arrj[i - 1][j - 1] + sumj[i - 1][j] + sumj[i][j - 1] - sumj[i - 1][j - 1];
            sumo[i][j] = arro[i - 1][j - 1] + sumo[i - 1][j] + sumo[i][j - 1] - sumo[i - 1][j - 1];
        }
    }

    for (int i = 0; i < k; i++) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        cout << sumj[c][d] - sumj[c][b - 1] - sumj[a - 1][d] + sumj[a - 1][b - 1] << " " << sumo[c][d] - sumo[c][b - 1] - sumo[a - 1][d] + sumo[a - 1][b - 1] << " " << sumi[c][d] - sumi[c][b - 1] - sumi[a - 1][d] + sumi[a - 1][b - 1] << "\n";

    }
    
}