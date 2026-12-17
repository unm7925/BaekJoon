#include <bits/stdc++.h>

/* 문제 수도 코드
    int n,m; 도시, 버스
    int INF = 1e9;
    int grid[101][101];

*/
using namespace std;

int N, M;
int INF = 1e9;
int grid[101][101];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N >> M;

    fill(&grid[0][0], &grid[0][0] + 101 * 101, INF);

    for (int i = 1; i <= N; i++)
    {
        grid[i][i] = 0;
    }

    for (int i = 0; i < M; i++)
    {
        int start, end, cost;
        cin >> start >> end >> cost;

        if (grid[start][end] > cost)
        {
            grid[start][end] = cost;
        }
    }

    for (int k = 1; k <= N; k++)
    {
        for (int i = 1; i <= N; i++)
        {
            for (int j = 1; j <= N; j++)
            {
                if (grid[i][j] >= grid[i][k] + grid[k][j])
                {
                    grid[i][j] = grid[i][k] + grid[k][j];
                }
            }
        }
    }

    for (int i = 1; i <= N; i++)
    {
        for (int j = 1; j <= N; j++)
        {
            if (grid[i][j] == INF)
                cout << 0 << " ";
            else
                cout << grid[i][j] << " ";
        }
        cout << "\n";
    }

    return 0;
}