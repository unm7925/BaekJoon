#include <bits/stdc++.h>

using namespace std;
/*
    N 도시 M 버스 A 출발 B 도착
    int INF = 1e9 => 최댓값 채우기용
    int prev[1001] => 경로 도시 순서대로 출력용 배열
    vec => 노선 출발, 도착, 코스트 저장용
    int cost[1001] => 최소 비용 출력 용 배열
    우선순위 큐 pq => 코스트 및 간선 저장용 ( 오름차순 )

    선언
    입력
    vec 푸시
    입력

    cost 배열 inf 채우기
    pq 푸시 비용,a

    pq 빌때까지 루프
    pq 값 빼기
    pq.2가 b 되면 => pq.1 값 출력 , prev 사이즈 출력 ,
    prev[다음] = 지금 → 갱신될 때마다 "직전 도시"를 덮어써서, 마지막엔 최단 경로의 직전 도시만 남음
도착하면 b부터 prev[]를 따라 a까지 거꾸로 모으고 → reverse
  (앞으로는 갈림길이 여러 개라 못 따라가고, 직전 도시는 하나뿐이라 거꾸로만 가능)
    pq.1이 cost[pq.2] 보다 작을경우 패스

    vec 1,2 값 다 빼고

    cost[pq.2] + vec2 < cost[vec1] 일경우
    cost[vec1] 갱신 및 푸시백
    prev pq.2 푸시
*/

int n, m, a, b;
int INF = 1e9;

vector<pair<int, int>> vec[1001];
int prev[1001];
int cost[1001];

priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> n >> m;

    for (int i = 0; i < m; i++)
    {
        int start, end, money;
        cin >> start >> end >> money;

        vec[start].push_back({end, money});
    }
    cin >> a >> b;

    fill(cost, cost + 1001, INF);
    pq.push({0, a});
    cost[a] = 0;

    while (!pq.empty())
    {
        int money = pq.top().first;
        int node = pq.top().second;

        pq.pop();

        if (money > cost[node])
            continue;

        if (node == b)
        {
            cout << money << "\n";

            int cur = b;
            vector<int> path;
            while (cur != a)
            {
                path.push_back(cur);
                cur = prev[cur];
            }
            path.push_back(a);
            reverse(path.begin(), path.end());
            cout << path.size() << "\n";
            for (int i = 0; i < path.size(); i++)
            {
                cout << path[i] << " ";
            }
            return 0;
        }

        for (int i = 0; i < vec[node].size(); i++)
        {
            int next = vec[node][i].first;
            int w = vec[node][i].second;

            if (cost[node] + w < cost[next])
            {
                cost[next] = cost[node] + w;
                pq.push({cost[next], next});
                prev[next] = node;
            }
        }
    }

    return 0;
}