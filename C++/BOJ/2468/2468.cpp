#include <iostream>
#include <vector>
#include <queue>

using namespace std;

vector<vector<int>> map(101, vector<int>(101));

int N;
int dr[4] = {1,0,-1,0};
int dc[4] = {0,1,0,-1};

void bfs(int r, int c, int boundary, vector<vector<bool>>& visited) {
    queue<pair<int,int>> q;
    q.push({r,c});
    visited[r][c] = true;
    while(!q.empty()) {
        auto cur = q.front();
        int row = cur.first;
        int col = cur.second;
        q.pop();
        for(int i = 0 ; i < 4 ; ++i) {
            int nr = row + dr[i];
            int nc = col + dc[i];
            if(nr < 0 || nr >= N || nc < 0 || nc >= N) continue;
            if(map[nr][nc] > boundary && !visited[nr][nc]) {
                visited[nr][nc] = true;
                q.push({nr, nc});
            }
        }
    }
}

int main() {
    cin >> N;
    int maxNum = 0;
    int minNum = 101;
    for(int i = 0 ; i < N ; ++i) {
        for(int j = 0 ; j < N ; ++j) {
            cin >> map[i][j];
            maxNum = max(maxNum, map[i][j]);
            minNum = min(minNum, map[i][j]);
        }
    }
    minNum = max(minNum-1, 0);

    int maxArea = 0;
    for(int boundary = minNum ; boundary < maxNum; ++boundary) {
        int area = 0;
        vector<vector<bool>> visited(101, vector<bool>(101, false));

        for(int i = 0 ; i < N ; ++i) {
            for(int j = 0 ; j < N ; ++j) {
                if(map[i][j] > boundary && !visited[i][j]) {
                    bfs(i,j,boundary,visited);
                    ++area;
                }
            }
        }
        maxArea = max(maxArea, area);
    }
    cout << maxArea << endl;
    return 0;
}