# BOJ 2468 - 안전 영역

## 문제 설명

- [문제 링크](https://www.acmicpc.net/problem/2468)
- 첫 줄에서 정사각형 격자의 한 변 길이 N을 읽고, 이어지는 N개 행에서 각 칸의 높이를 입력받는다.
- 높이가 수위 이하인 칸은 잠기며, 잠기지 않은 칸끼리 상하좌우로 이어진 연결 요소를 각각 하나의 영역으로 센다.
- 아무 칸도 잠기지 않는 경우를 포함해 수위별 영역 개수를 비교하고 최댓값을 한 줄에 출력한다.

## 알고리즘 유형

- 수위 완전 탐색과 너비 우선 탐색을 이용한 격자 연결 요소 계산이다.

## 아이디어

- 높이는 이차원 배열에 저장하고, 수위마다 방문 배열을 초기화하며, 너비 우선 탐색에는 좌표를 담는 큐를 사용한다.
- 높이가 수위보다 큰 미방문 칸에서 탐색을 시작하고 큐에 넣는 즉시 방문 처리해 같은 칸의 중복 삽입을 방지한다.
- 최저 높이보다 하나 낮은 수위에서 전체 격자가 드러나는 경우를 확인하고, 최고 높이 이상의 수위에서는 모든 칸이 잠겨 최댓값이 커질 수 없으므로 탐색을 생략한다.

## 시간복잡도

- 실제 제약에서는 격자 한 변이 최대 100이고 높이가 1 이상 100 이하이므로 최대 100개 수위를 검사하며, 원본 코드는 높이 배열과 방문 배열에 각각 101×101칸을 할당한다.
- 배열을 N×N으로 일반화하고 검사하는 수위 수를 K라 하면, 수위마다 방문 배열을 초기화하고 각 칸과 그 이웃을 상수 번씩 확인하므로 전체 시간 복잡도는 O(KN²)이다.
- 일반화한 공간 복잡도는 높이 배열, 방문 배열, 탐색 큐가 각각 최대 O(N²) 공간을 사용하므로 O(N²)이다.

## 풀이 과정

1. 격자 크기와 칸별 높이를 읽으며 최저 높이와 최고 높이를 기록한다.
2. 최저 높이보다 하나 낮은 값부터 최고 높이 직전까지 수위를 올리며 방문 배열과 영역 개수를 초기화한다.
3. 격자를 순회하면서 수위보다 높은 미방문 칸을 발견하면 너비 우선 탐색으로 같은 영역의 칸을 모두 방문하고 영역 개수를 하나 늘린다.
4. 수위별 영역 개수로 최댓값을 갱신하고 모든 수위의 검사가 끝나면 최댓값을 출력한다.

## 코드 설명

```cpp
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
```

- 큐에서 꺼낸 좌표의 상하좌우를 확인하고 격자 범위 안에 있는 이웃만 검사한다.
- 수위보다 높은 미방문 이웃은 방문 처리한 뒤 큐에 추가한다.

```cpp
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
```

- 격자의 높이를 읽으며 최댓값과 최솟값을 갱신하고, 최솟값보다 하나 낮은 값을 음이 아닌 시작 수위로 설정한다.

```cpp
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
```

- 각 수위에서 방문 기록을 새로 만들고 탐색을 시작할 때마다 해당 수위의 영역 개수를 하나 늘린다.
- 수위별 영역 개수의 최댓값을 유지한 뒤 마지막에 출력한다.
