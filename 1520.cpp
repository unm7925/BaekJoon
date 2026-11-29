#include <bits/stdc++.h>

using namespace std;

int n, m;
int grid[500][500];
int dp[500][500];

int dy[4] = {-1, 1, 0, 0};
int dx[4] = {0, 0, -1, 1};

int dfs(int y, int x)
{

    if (y == n - 1 && x == m - 1)
        return 1;

    if (dp[y][x] != -1)
    {
        return dp[y][x];
    }
    int sum = 0;
    for (int i = 0; i < 4; i++)
    {
        int ny = y + dy[i];
        int nx = x + dx[i];
        if (0 <= nx && 0 <= ny && nx < m && ny < n && grid[ny][nx] < grid[y][x])
        {
            sum += dfs(ny, nx);
        }
    }
    dp[y][x] = sum;
    return dp[y][x];
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    cin >> n >> m;

    memset(dp, -1, sizeof(dp));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> grid[i][j];
        }
    }
    if (n == 0 || m == 0)
    {
        cout << 0;
    }
    cout << dfs(0, 0);
    return 0;
}