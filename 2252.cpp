#include <bits/stdc++.h>

using namespace std;

/*
학생 N, 결과 M개
A > B => A가  B보다 왼쪽으로만 정렬되어있으면 상관없음.
vector<int> vec[32001] 특정 a보다 뒤에 서있는 학생 리스트
queue<int> que 지금 설 수 있는 학생 들
int cnt[32001] 앞에 있는거 제거 용
*/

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
            que.push(i);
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