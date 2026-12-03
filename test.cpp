#include <bits/stdc++.h>

using namespace std;

/*

 */
int m, k;
int times[100001];

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> m >> k;

    queue<int> que;

    que.push(m);

    memset(times, -1, sizeof(times));

    times[m] = 0;
    while (!que.empty())
    {
        int x = que.front();

        int dx[3] = {x - 1, x + 1, 2 * x};
        que.pop();

        for (int i = 0; i < 3; i++)
        {
            int nx = dx[i];

            if (0 <= nx && nx <= 100000 && times[nx] == -1)
            {
                que.push(nx);
                times[nx] = times[x] + 1;
            }
        }
    }
    cout << times[k];

    return 0;
}