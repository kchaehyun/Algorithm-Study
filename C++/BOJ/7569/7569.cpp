#include <iostream>
#include <vector>
#include <queue>

using namespace std;

vector<vector<vector<int>>> map(101, vector<vector<int>>(101, vector<int>(101)));
vector<vector<vector<bool>>> visited(101, vector<vector<bool>>(101, vector<bool>(101)));
int dir[6][3] = {{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}};

struct node {
    int h,r,c;
};

int main() {
    int M, N, H;
    cin >> M >> N >> H;
    int n;
    int cnt = 0;
    queue<node> q;
    for(int i = 0 ; i < H ; ++i) {
        for(int j = 0 ; j < N ; ++j) {
            for(int k = 0 ; k < M ; ++k) {
                cin >> n;
                map[i][j][k] = n;
                if(n == 1) {
                    q.push({i,j,k});
                    visited[i][j][k] = true;
                }
                else if(n == 0) ++cnt;
            }
        }
    }

    
    if(cnt != 0) {
        int maxDay = 0;
        while(!q.empty()) {
            node cur = q.front();
            q.pop();
            for(int i = 0 ; i < 6 ; ++i) {
                int nh = cur.h + dir[i][0];
                int nr = cur.r + dir[i][1];
                int nc = cur.c + dir[i][2];
                if(nh < 0 || nh >= H || nr < 0 || nr >= N || nc < 0 || nc >= M) continue;
                if(map[nh][nr][nc] == 0 && !visited[nh][nr][nc]) {
                    visited[nh][nr][nc] = true;
                    map[nh][nr][nc] = map[cur.h][cur.r][cur.c] + 1;
                    maxDay = max(maxDay, map[nh][nr][nc]);
                    q.push({nh,nr,nc});
                    --cnt;
                }
            }
        }
        if(cnt != 0) cout << -1 << endl;
        else cout << maxDay-1 << endl;
    }
    else cout << 0 << endl;
    
    return 0;
}