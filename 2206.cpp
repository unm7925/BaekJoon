#include <bits/stdc++.h>

using namespace std;
struct Node
{
    int qy, qx;
    int broken;
    int qdist;
};

bool visitied[2][1000][1000];
string grid[1000];

int n, m;

queue<Node> que;

int dy[4] = {-1, 1, 0, 0};
int dx[4] = {0, 0, -1, 1};

int bfs()
{
    while (!que.empty())
    {
        int y = que.front().qy;
        int x = que.front().qx;
        int bk = que.front().broken;
        int dist = que.front().qdist;

        if (y == n - 1 && x == m - 1)
        {
            return dist;
        }

        que.pop();

        for (int i = 0; i < 4; i++)
        {
            int ny = y + dy[i];
            int nx = x + dx[i];
            int nbreak = bk;

            if (0 > ny || ny >= n || 0 > nx || nx >= m)
                continue;

            if (grid[ny][nx] == '1')
            {
                if (bk == 1)
                    continue;

                nbreak = 1;
            }

            if (visitied[nbreak][ny][nx])
                continue;

            visitied[nbreak][ny][nx] = true;

            que.push({ny, nx, nbreak, dist + 1});
        }
    }
    return -1;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> n >> m;

    for (int i = 0; i < n; i++)
    {
        cin >> grid[i];
    }
    que.push({0, 0, 0, 1});
    visitied[0][0][0] = true;
    cout << bfs();
    return 0;
}