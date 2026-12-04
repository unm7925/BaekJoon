#include <bits/stdc++.h>

using namespace std;

/*

 */
struct Node
{
    int y;
    int x;
    int broken;
    int dist;
};

int n, m;
bool visited[2][1000][1000];
string grid[1000];

int dy[4] = {-1, 1, 0, 0};
int dx[4] = {0, 0, -1, 1};

queue<Node> que;

int bfs()
{
    while (!que.empty())
    {
        Node node = que.front();
        int by = node.y;
        int bx = node.x;
        int bBroken = node.broken;
        int bDist = node.dist;

        que.pop();

        if (by == n - 1 && bx == m - 1)
        {
            return bDist;
        }

        for (int i = 0; i < 4; i++)
        {
            int ny = by + dy[i];
            int nx = bx + dx[i];
            int nbreak = bBroken;

            if (ny < 0 || n <= ny || nx < 0 || m <= nx)
                continue;

            if (grid[ny][nx] == '1')
            {
                if (nbreak == 0)
                    nbreak = 1;
                else
                    continue;
            }
            if (visited[nbreak][ny][nx] == true)
                continue;

            que.push({ny, nx, nbreak, bDist + 1});
            visited[nbreak][ny][nx] = true;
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
    visited[0][0][0] = true;
    int answer = bfs();

    cout << answer;

    return 0;
}