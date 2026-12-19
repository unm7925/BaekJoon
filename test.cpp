#include <bits/stdc++.h>

/* 문제 수도 코드
    int n,m;
    int cnt[32001] => x 앞에 있어야 할 숫자 갯수
    vector<int> vec[32001] => x보다 뒤에 있을 숫자들 꺼내는 용도
    queue<int> que => 앞에서부터 천천히 꺼내는 용도
*/
using namespace std;

int N, M;
int cnt[32001];
vector<int> vec[32001];
queue<int> que;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N >> M;

    for (int i = 0; i < M; i++)
    {
        int a, b;
        cin >> a >> b;
        vec[a].push_back(b);
        cnt[b]++;
    }

    for (int i = 1; i <= N; i++)
    {
        if (cnt[i] == 0)
        {
            que.push(i);
        }
    }

    while (!que.empty())
    {
        int x = que.front();

        que.pop();
        cout << x << " ";

        for (int i = 0; i < vec[x].size(); i++)
        {
            int y = vec[x][i];
            cnt[y]--;
            if (cnt[y] == 0)
                que.push(y);
        }
    }

    return 0;
}