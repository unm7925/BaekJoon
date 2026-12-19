#include <bits/stdc++.h>

using namespace std;

/*
    int T = > 테스트 케이스
    int N 건물, K 순서 규칙
    int cnt[1001];
    int done[1001];
    vector<int> vec[1001];
    queue<int> que;
*/
int N, K;
int cnt[1001];
int D[1001];
int done[1001];
vector<int> vec[1001];
queue<int> que;

void Build()
{
    cin >> N >> K;
    fill(cnt, cnt + 1001, 0);
    fill(done, done + 1001, 0);
    for (int i = 1; i <= N; i++)
    {
        vec[i].clear();
    }
    for (int i = 1; i <= N; i++)
    {
        int a;
        cin >> a;
        D[i] = a;
    }
    for (int i = 0; i < K; i++)
    {
        int x, y;
        cin >> x >> y;
        vec[x].push_back(y);
        cnt[y]++;
    }
    int W;
    cin >> W;

    for (int i = 1; i <= N; i++)
    {
        if (cnt[i] == 0)
        {
            done[i] = D[i];
            que.push(i);
        }
    }
    while (!que.empty())
    {
        int x = que.front();
        que.pop();
        for (int i = 0; i < vec[x].size(); i++)
        {
            int y = vec[x][i];
            done[y] = max(done[y], done[x] + D[y]);
            cnt[y]--;
            if (cnt[y] == 0)
            {
                que.push(y);
            }
        }
    }
    cout << done[W] << "\n";
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int T;
    cin >> T;

    for (int i = 0; i < T; i++)
    {
        Build();
    }

    return 0;
}