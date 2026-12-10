#include <iostream>
#include <vector>
#include <queue>

using namespace std;

struct node {
    int r;
    int c;
    int day;
};

int main() {
    int N, M;
    cin >> M >> N;
    vector<vector<int>> map(N, vector<int>(M));
    queue<node> q;
    int cnt = 0;
    int dr[4] = {1,0,-1,0};
    int dc[4] = {0,1,0,-1};
    for(int i = 0 ; i < N ; ++i) {
        for(int j = 0 ; j < M ; ++j) {
            cin >> map[i][j];
            if(map[i][j] == 0) cnt++;
            else if(map[i][j] == 1) q.push({i,j,0});
        }
    }

    int maxDay = 0;
    while(!q.empty()) {
        node cur = q.front();
        q.pop();
        // cout << cur.r << " " << cur.c << " " << cur.day << endl;
        maxDay = max(cur.day, maxDay);
        // for(int i = 0 ; i < N ; ++i) {
        //     for(int j = 0 ; j < M ; ++j) {
        //         cout <<  map[i][j] << " ";
        //     }
        //     cout << endl;
        // }
        // if(cnt == 0) {
        //     break;
        // }
        for(int i = 0 ; i < 4 ; ++i) {
            int nr = cur.r + dr[i];
            int nc = cur.c + dc[i];
            if(nr < 0 || nr >= N || nc < 0 || nc >= M) continue;
            if(map[nr][nc] == 0) {
                map[nr][nc] = 2;
                q.push({nr,nc,cur.day+1});
                cnt--;
            }
        }
    }
    if(!cnt) cout << maxDay << endl;
    else cout << -1 << endl;
    return 0;
}