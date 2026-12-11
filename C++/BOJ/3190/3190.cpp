#include <iostream>
#include <vector>
#include <queue>
#include <deque>

using namespace std;

vector<vector<int>> map(101, vector<int>(101,0));
int N;
int dir[4][2] = {{0,1}, {1,0}, {0,-1}, {-1,0}};

void moveHead(int& r, int& c, int d) {
    r += dir[d][0];
    c += dir[d][1];
}

int main() {
    int K;
    cin >> N;
    cin >> K;
    int ar, ac;
    for(int i = 0 ; i < K ; ++i) {
        cin >> ar >> ac;
        map[ar-1][ac-1] = 1;
    }
    int L;
    int X;
    char C;
    queue<pair<int, char>> dirs;
    cin >> L;
    for(int i = 0 ; i < L ; ++i) {
        cin >> X >> C;
        dirs.push({X,C});
    }

    int time = 0;
    int r = 0 , c = 0, d = 0;
    deque<pair<int,int>> snake;
    snake.push_front({0,0});
    map[0][0] = 2;
    while(1) {
        ++time;
        moveHead(r,c,d);

        if(r < 0 || r >= N || c < 0 || c >= N) break;
        if(map[r][c] == 2) break;

        snake.push_front({r,c});
        if(map[r][c] == 1) {
            map[r][c] = 2;
        }
        else if(map[r][c] == 0) {
            map[r][c] = 2;
            map[snake.back().first][snake.back().second] = 0;
            snake.pop_back();
        }
        while(!dirs.empty() && dirs.front().first == time) {
            if(dirs.front().second == 'L')
                d = (d+3)%4;
            else if(dirs.front().second == 'D')
                d = (d+1)%4;
            dirs.pop();
        }
    }
    cout << time << endl;
    return 0;
}