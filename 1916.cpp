#include <bits/stdc++.h>

using namespace std;

/*
    n,m 받기
    m 줄 출발 도착 비용

    출발도시 , 도착도시

    dist[도착도시] => 정답
    dist[] fill로 1e9값 다 넣기
    dist[출발도시] = 0;

    vec에 m줄 하나씩 다 넣기

    pq에 처음 0,출발도시

    빌때까지 돌리면서 값비교해서 최솟값 쌓아넣기

    같은 도시가 갱신될 때마다 pq에 또 들어감
    → 꺼낸 비용이 dist보다 크면 이미 더 싸게 처리한 옛날 기록이라 건너뜀
    →   안 하면 같은 도시를 여러 번 처리해서 시간 초과

    마지막에 dist 도착도시 출력
*/

int n, m;
int s, e;
int INF = 1e9;
int dist[1001];

vector<pair<int, int>> vec[1001];

priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> n >> m;

    for (int i = 0; i < m; i++)
    {
        int start, end, cost;
        cin >> start >> end >> cost;

        vec[start].push_back({end, cost});
    }

    cin >> s >> e;

    fill(dist, dist + 1001, INF);

    pq.push({0, s});

    dist[s] = 0;

    while (!pq.empty())
    {
        int cost = pq.top().first;
        int bus = pq.top().second;

        pq.pop();

        if (cost > dist[bus])
            continue;
        if (bus == e)
            break;

        for (int i = 0; i < vec[bus].size(); i++)
        {
            int end = vec[bus][i].first;
            int b_cost = vec[bus][i].second;
            if (dist[bus] + b_cost < dist[end])
            {
                dist[end] = dist[bus] + b_cost;
                pq.push({dist[end], end});
            }
        }
    }
    cout << dist[e];
    return 0;
}