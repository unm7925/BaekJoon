#include <bits/stdc++.h>

/* 문제 수도 코드
    int N E V1 V2 선언
    int INF = 1e9;

    vector<pair<int,int>> grid[800];

    함수 안 int dist[801];

    함수 안 pq<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>> pq;

    함수 안 dist, pq → 전역이면 이전 호출 결과가 남아서 다음 구간 계산에 섞임

    for문 돌릴 때 start, end 벡터에 푸시백 하는거 반대로도 푸시백해줌 ( 양방이라서 )
    4. inf 값합산으로 값범위 터져서 ?

*/
using namespace std;

int INF = 1e9;

vector<pair<int, int>> grid[801];

int distanceVec(int A, int B)
{
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    int dist[801];
    fill(dist, dist + 801, INF);
    dist[A] = 0;
    pq.push({0, A});

    while (!pq.empty())
    {
        int distance = pq.top().first;
        int node = pq.top().second;

        pq.pop();

        if (distance > dist[node])
            continue;

        if (node == B)
        {
            return dist[node];
        }

        for (int i = 0; i < grid[node].size(); i++)
        {
            int end = grid[node][i].first;
            int dt = grid[node][i].second;

            if (dist[node] + dt < dist[end])
            {
                dist[end] = dist[node] + dt;
                pq.push({dist[end], end});
            }
        }
    }

    return INF;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int N, E, V1, V2;

    cin >> N >> E;

    for (int i = 0; i < E; i++)
    {
        int start, end, distance;
        cin >> start >> end >> distance;
        grid[start].push_back({end, distance});
        grid[end].push_back({start, distance});
    }

    cin >> V1 >> V2;

    long long dtA = (long long)distanceVec(1, V1) + distanceVec(V1, V2) + distanceVec(V2, N);
    long long dtB = (long long)distanceVec(1, V2) + distanceVec(V2, V1) + distanceVec(V1, N);

    long long dt = dtA < dtB ? dtA : dtB;

    if (dt >= INF)
    {
        cout << -1;
    }
    else
        cout << dt;

    return 0;
}