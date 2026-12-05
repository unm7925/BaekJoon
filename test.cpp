#include <bits/stdc++.h>

using namespace std;

/*

 */
int n, m, k;
string grid[1000];
bool visited[11][1000][1000];

struct Node
{
    int y;
    int x;
    int broken;
    int dist;
};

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
        int bbroken = node.broken;
        int distance = node.dist;

        if (by == n - 1 && bx == m - 1)
            return distance;

        que.pop();
        for (int i = 0; i < 4; i++)
        {
            int ny = by + dy[i];
            int nx = bx + dx[i];
            int nb = bbroken;

            if (ny < 0 || ny >= n || nx < 0 || nx >= m)
                continue;
            if (grid[ny][nx] == '1')
            {
                if (nb < k)
                {
                    nb++;
                }
                else
                    continue;
            }
            if (visited[nb][ny][nx] == true)
                continue;
            que.push({ny, nx, nb, distance + 1});
            visited[nb][ny][nx] = true;
        }
    }
    return -1;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> n >> m >> k;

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