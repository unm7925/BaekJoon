#include <bits/stdc++.h>

using namespace std;

int n, k;
int times[100001];
queue<int> que;
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> n >> k;

    que.push(n);
    memset(times, -1, sizeof(times));
    times[n] = 0;
    while (!que.empty())
    {
        int x = que.front();
        int dx[3] = {x - 1, x + 1, 2 * x};
        que.pop();

        for (int i = 0; i < 3; i++)
        {
            int nx = dx[i];
            if (nx >= 0 && nx <= 100000 && times[nx] == -1)
            {
                que.push(nx);
                times[nx] = times[x] + 1;
            }
        }
    }

    cout << times[k];
    return 0;
}