#include <vector>
#include <iostream>
#include <queue>

using namespace std;

struct node {
    int r;
    int c;
    int cnt;
};

int main() {
    int N, M;
    cin >> N >> M;
    vector<string> map(N);
    for(int i = 0 ; i < N ; ++i) cin >> map[i];
    
    int dr[4] = {1,0,-1,0};
    int dc[4] = {0,1,0,-1};

    queue<node> q;
    q.push({0,0,0});
    map[0][0] = 2;
    int cnt = 1;
    while(!q.empty()) {
        node cur = q.front();
        q.pop();
        int r = cur.r;
        int c = cur.c;
        int cnt = cur.cnt;
        if(r == N-1 && c == M-1) {
            cout << cnt+1 << endl;
            break;
        }
        for(int i = 0 ; i < 4 ; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];
            if(nr < 0 || nr >= N || nc < 0 || nc >= M) continue;
            if(map[nr][nc] == '1') {
                q.push({nr,nc,cnt+1});
                map[nr][nc] = '2';
            }
        }
    }
    return 0;
}