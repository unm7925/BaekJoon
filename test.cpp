#include <bits/stdc++.h>

using namespace std;

int n;
int m = 0;
int group = 0;
string grid[50];
bool visited[50];

/*
n == 1일경우 수정 할 필요없어서 0회
도시 하나가 아에 아무것도 이어지지않을경우 불가능으로 -1
도로의 수가 도시의 수 -1 보다 적을 경우 불가능 -1
횟수는 총 그륩의 수 -1회가 최소
*/
void dfs(int current)
{
    if (visited[current] == true)
        return;

    visited[current] = true;
    for (int i = 0; i < n; i++)
    {
        if (grid[current][i] == 'Y')
        {
            dfs(i);
        }
    }
}
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> n;

    if (n == 1)
    {
        cout << 0;
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        int count = 0;
        cin >> grid[i];
        for (int j = 0; j < n; j++)
        {
            if (grid[i][j] == 'Y')
            {
                m++;
                count++;
            }
        }
        if (count == 0)
        {
            cout << -1;
            return 0;
        }
    }

    if (m / 2 < n - 1)
    {
        cout << -1;
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        if (visited[i] == false)
        {
            dfs(i);
            group++;
        }
    }

    cout << group - 1;
    return 0;
}