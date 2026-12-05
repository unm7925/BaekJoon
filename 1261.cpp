#include <bits/stdc++.h>

using namespace std;

/*
    n,m 좌표
    string으로 맵 받기
    벽 갯수가 한정되지 않아서 int 값으로 해서 최솟값 받기
    node 스트럭트에 y,x, broren 받기
    bfs돌리면서 부순 벽 갯수 많은 곳은 continue로 패싱
    나머지는 일반과같음
*/
int n, m;

string grid[100];
int wall[100][100];

struct Node
{
    int y;
    int x;
    int broken;
};
queue<Node> que;

int dy[4] = {-1, 1, 0, 0};
int dx[4] = {0, 0, -1, 1};

int bfs()
{
    while (!que.empty())
    {
        Node node = que.front();
        int by = node.y;
        int bx = node.x;
        int bk = node.broken;
        que.pop();

        for (int i = 0; i < 4; i++)
        {
            int ny = by + dy[i];
            int nx = bx + dx[i];
            int nb = bk;

            if (ny < 0 || ny >= n || nx < 0 || nx >= m)
                continue;

            if (grid[ny][nx] == '1')
            {
                nb += 1;
            }
            if (nb < wall[ny][nx])
            {
                wall[ny][nx] = nb;
                que.push({ny, nx, nb});
            }
            else
                continue;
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

    que.push({0, 0, 0});
    fill(&wall[0][0], &wall[0][0] + 100 * 100, 1e9);
    wall[0][0] = 0;
    int answer = bfs();

    cout << answer;
    return 0;
}