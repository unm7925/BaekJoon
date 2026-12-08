#include <bits/stdc++.h>

using namespace std;

/*
n m 행 열 받기
grid string으로 그리기
node y , x , broken 값 받기
deq로 bfs 구현하기
wall[100][100] 으로 방문값 , 최소 벽 뚫값 저장하기 ( 방문은 -1로 설정해서 -1아닐땐 안감 )
벽 부시는거의 최소값을 해야하기때문에
빈방이면 앞, 벽있는 곳은 뒤로해서 벽있는건 꺼내는 순서를나중으로 미룸으로써 최솟값 빨리 구하기.
2. 벽 있는 부분을 뒤로 미룸으로써 어차피 제일 빨리 발견되는게 최솟값일테니까
 */
int n, m;

struct Node
{
    int y;
    int x;
    int broken;
};

string grid[100];
int wall[100][100];

deque<Node> deq;

int dy[4] = {-1, 1, 0, 0};
int dx[4] = {0, 0, -1, 1};

int bfs()
{
    while (!deq.empty())
    {
        Node node = deq.front();

        int by = node.y;
        int bx = node.x;
        int bb = node.broken;

        deq.pop_front();

        if (by == n - 1 && bx == m - 1)
            return wall[by][bx];

        for (int i = 0; i < 4; i++)
        {
            int ny = by + dy[i];
            int nx = bx + dx[i];
            int nb = bb;

            if (ny < 0 || n <= ny || nx < 0 || m <= nx)
                continue;
            if (wall[ny][nx] != -1)
                continue;
            if (grid[ny][nx] == '1')
            {
                nb += 1;
                deq.push_back({ny, nx, nb});
            }
            else
            {
                deq.push_front({ny, nx, nb});
            }
            wall[ny][nx] = nb;
        }
    }
    return wall[n - 1][m - 1];
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> m >> n;

    for (int i = 0; i < n; i++)
    {
        cin >> grid[i];
    }

    memset(wall, -1, sizeof(wall));
    wall[0][0] = 0;
    deq.push_front({0, 0, 0});
    int answer = bfs();
    cout << answer;
    return 0;
}