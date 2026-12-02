#include <bits/stdc++.h>

using namespace std;

/*

 */
int m, n;
int grid[1000][1000];
queue<pair<int, int>> que;
int day[1000][1000];

int dy[4] = {-1, 1, 0, 0};
int dx[4] = {0, 0, -1, 1};

void bfs()
{
    while (!que.empty())
    {
        int y = que.front().first;
        int x = que.front().second;

        que.pop();

        for (int i = 0; i < 4; i++)
        {
            int ny = y + dy[i];
            int nx = x + dx[i];
            if (0 <= ny && ny < n && 0 <= nx && nx < m && grid[ny][nx] == 0)
            {
                que.push({ny, nx});
                grid[ny][nx] = 1;
                day[ny][nx] = day[y][x] + 1;
            }
        }
    }
}
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> m >> n;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> grid[i][j];
            if (grid[i][j] == 1)
            {
                que.push({i, j});
            }
        }
    }

    bfs();

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (grid[i][j] == 0)
            {
                cout << -1;
                return 0;
            }
        }
    }

    int best = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (best < day[i][j])
            {
                best = day[i][j];
            }
        }
    }
    cout << best;
    return 0;
}