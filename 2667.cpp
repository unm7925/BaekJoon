#include <bits/stdc++.h>

using namespace std;

int n;
string grid[25];
bool visited[25][25];

vector<int> vec;

int dy[4] = {-1, 1, 0, 0};
int dx[4] = {0, 0, -1, 1};

int dfs(int y, int x)
{
    if (visited[y][x] == true)
    {
        return 0;
    }
    visited[y][x] = true;

    int sum = 0;
    for (int i = 0; i < 4; i++)
    {
        int ny = y + dy[i];
        int nx = x + dx[i];

        if (0 <= ny && ny < n && 0 <= nx && nx < n)
        {
            if (grid[ny][nx] == '1')
            {
                sum += dfs(ny, nx);
            }
        }
    }
    return sum + 1;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cin >> grid[i];
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (grid[i][j] == '1' && visited[i][j] == false)
            {
                int house = dfs(i, j);
                vec.push_back(house);
            }
        }
    }

    cout << vec.size();
    cout << "\n";
    sort(vec.begin(), vec.end());
    for (int i = 0; i < vec.size(); i++)
    {
        cout << vec[i] << "\n";
    }
    return 0;
}