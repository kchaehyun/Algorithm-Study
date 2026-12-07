#include <vector>
#include <iostream>

using namespace std;

int N, M;

bool check(int r, int c, vector<vector<int>>& map) {
    if(r > 1 && map[r-1][c] == 0) return true;
    if(c > 1 && map[r][c-1] == 0) return true;
    if(r < N-1 && map[r+1][c] == 0) return true;
    if(c < M-1 && map[r][c+1] == 0) return true;
    return false;
}

bool checkBack(int r, int c, int d, vector<vector<int>>& map) {
    if(d == 0) {
        if(map[r+1][c] == 1) return false;
    }
    else if(d == 1) {
        if(map[r][c-1] == 1) return false;
    }
    else if(d == 2) {
        if(map[r-1][c] == 1) return false;
    }
    else if(d == 3) {
        if(map[r][c+1] == 1) return false;
    }
    return true;
}

bool checkForward(int r, int c, int d, vector<vector<int>>& map) {
    if(d == 0) {
        if(map[r-1][c] == 0) return true;
    }
    else if(d == 1) {
        if(map[r][c+1] == 0) return true;
    }
    else if(d == 2) {
        if(map[r+1][c] == 0) return true;
    }
    else if(d == 3) {
        if(map[r][c-1] == 0) return true;
    }
    return false;
}

void moveBack(int& r, int& c, int d, vector<vector<int>>& map) {
    if(d == 0) {
        ++r;
    }
    else if(d == 1) {
        --c;
    }
    else if(d == 2) {
        --r;
    }
    else if(d == 3) {
        ++c;
    }
}

void moveForward(int& r, int& c, int d, vector<vector<int>>& map) {
    if(d == 0) {
        --r;
    }
    else if(d == 1) {
        ++c;
    }
    else if(d == 2) {
        ++r;
    }
    else if(d == 3) {
        --c;
    }
}

int main() {
    // int N, M;
    int r, c, d;
    cin >> N >> M;
    cin >> r >> c >> d;
    vector<vector<int>> map(N, vector<int>(M));
    for(int i = 0 ; i < N ; ++i) {
        for(int j = 0 ; j < M ; ++j) {
            cin >> map[i][j];
        }
    }
    int answer = 0;
    while(1) {
        if(map[r][c] == 0) {
            answer++;
            map[r][c] = 2;
        }
        if(!check(r,c,map)) {
            if(checkBack(r,c,d,map)) {
                moveBack(r,c,d,map);
                // continue;
            }
            else break;
        }
        else if(check(r,c,map)) {
            d = (d+3)%4;
            if(checkForward(r,c,d,map))
                moveForward(r,c,d,map);   
        }
    }
    cout << answer << endl;
    return 0;
}