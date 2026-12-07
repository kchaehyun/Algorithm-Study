#include <vector>
#include <iostream>
#include <queue>

using namespace std;

int n, m;

int bfs(int r, int c, vector<vector<int>>& map, vector<vector<bool>>& visited) {
    visited[r][c] = true;
    int dr[4] = {-1,0,1,0};
    int dc[4] = {0,1,0,-1};
    queue<pair<int,int>> q;
    q.push({r,c});

    int cnt = 1;
    while(!q.empty()) {
        auto cur = q.front();
        q.pop();
        int row = cur.first;
        int col = cur.second;
        for(int i = 0 ; i < 4 ; ++i) {
            int nr = row + dr[i];
            int nc = col + dc[i];
            if(nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
            if(map[nr][nc] == 1 && !visited[nr][nc]) {
                visited[nr][nc] = true;
                q.push({nr,nc});
                ++cnt;
            }
        }
    }
    return cnt;
}

int main() {
    cin >> n >> m;
    vector<vector<int>> map(n, vector<int>(m));
    for(int i = 0 ; i < n ; ++i)
        for(int j = 0 ; j < m ; ++j)
            cin >> map[i][j];
    vector<vector<bool>> visited(n, vector<bool>(m,false));

    int num = 0;
    int maxSize = 0;
    for(int i = 0 ; i < n ; ++i) {
        for(int j = 0 ; j < m ; ++j) {
            if(map[i][j] == 1 && !visited[i][j]) {
                ++num;
                maxSize = max(maxSize, bfs(i,j,map,visited));
            }
        }
    }
    cout << num << endl << maxSize << endl;
    return 0;
}