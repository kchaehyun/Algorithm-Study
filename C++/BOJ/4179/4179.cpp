#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const int INF = 1e9;
vector<vector<char>> map(1001, vector<char>(1001));
vector<vector<int>> visited(1001, vector<int>(1001,INF));

int main() {
    int R, C;
    cin >> R >> C;
    
    queue<pair<int,int>> q;
    queue<pair<int,int>> fire;
    int dr[4] = {1,0,-1,0};
    int dc[4] = {0,1,0,-1};
    int jr, jc;

    for(int i = 0 ; i < R ; ++i) {
        for(int j = 0 ; j < C ; ++j) {
            cin >> map[i][j];
            if(map[i][j] == 'J') {
                jr = i;
                jc = j;
                q.push({i,j});
            }
            else if(map[i][j] == 'F') {
                fire.push({i,j});
                visited[i][j] = 1;
            }
        }
    }

    while(!fire.empty()){
        auto cur = fire.front();
        fire.pop();
        for(int i = 0 ; i < 4 ; ++i) {
            int nr = cur.first + dr[i];
            int nc = cur.second + dc[i];
            if(nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if(map[nr][nc] == '#') continue;
            else if(map[nr][nc] != 'F' && visited[nr][nc] == INF) {
                fire.push({nr,nc});
                visited[nr][nc] = visited[cur.first][cur.second]+1;
            }
        }
    }

    visited[jr][jc] = 1;
    int ans = 0;
    while(!q.empty()) {
        auto cur = q.front();
        q.pop();
        int r = cur.first;
        int c = cur.second;
        if(r == 0 || r == R-1 || c == 0 || c == C-1) {
            ans = visited[r][c];
            break;
        }
        for(int i = 0 ; i < 4 ; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];
            if(nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if(map[nr][nc] == '#') continue;
            else if(map[nr][nc] == '.' && visited[nr][nc] > visited[r][c]+1) {
                q.push({nr,nc});
                visited[nr][nc] = visited[r][c]+1;
            }
        }
    }

    if(ans) cout << ans << endl;
    else cout << "IMPOSSIBLE" << endl;
    return 0;
}