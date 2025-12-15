#include <algorithm>
#include <climits>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class HungarianAlgorithm {
 private:
  int n;
  vector<vector<int>> cost;  // 代价矩阵
  vector<int> u, v;          // 节点标签
  vector<int> match;         // match[j] = i：目标点j匹配车辆i
  vector<bool> used;         // 访问标记
  vector<int> prev;          // 路径前驱
  int INF = INT_MAX / 2;

 public:
  HungarianAlgorithm(const vector<vector<int>>& cost_matrix)
      : cost(cost_matrix), n(cost_matrix.size()) {
    u.resize(n + 1);
    v.resize(n + 1);
    match.resize(n + 1, -1);
    used.resize(n + 1);
    prev.resize(n + 1, -1);
  }

  bool bfs(int i) {
    queue<int> q;
    q.push(i);
    fill(used.begin(), used.end(), false);
    fill(prev.begin(), prev.end(), -1);
    int min_delta = INF;

    while (!q.empty()) {
      int u_node = q.front();
      q.pop();
      used[u_node] = true;

      for (int v_node = 1; v_node <= n; ++v_node) {
        if (!used[v_node]) {
          int delta = u[u_node] + v[v_node] - cost[u_node - 1][v_node - 1];
          if (delta == 0) {
            used[v_node] = true;
            prev[v_node] = u_node;
            if (match[v_node] == -1) {
              // 回溯更新匹配
              while (v_node != -1) {
                int p = prev[v_node];
                int next_v = match[p];
                match[p] = v_node;
                match[v_node] = p;
                v_node = next_v;
              }
              return true;
            }
            q.push(match[v_node]);
          } else if (delta < min_delta) {
            min_delta = delta;
          }
        }
      }
    }

    // 调整标签
    for (int k = 1; k <= n; ++k) {
      if (used[k]) {
        u[k] -= min_delta;
        v[k] += min_delta;
      }
    }
    return false;
  }

  pair<vector<int>, int> solve() {
    // 初始化u为每行最大值
    for (int i = 1; i <= n; ++i) {
      u[i] = *max_element(cost[i - 1].begin(), cost[i - 1].end());
    }

    // 为每个车辆寻找匹配
    for (int i = 1; i <= n; ++i) {
      while (!bfs(i));
    }

    // 计算结果
    vector<int> match_result(n);  // match_result[车辆i] = 目标点j
    int total_cost = 0;
    for (int i = 1; i <= n; ++i) {
      int vehicle_idx = i - 1;
      int target_idx = match[i] - 1;
      match_result[vehicle_idx] = target_idx;
      total_cost += cost[vehicle_idx][target_idx];
    }

    return {match_result, total_cost};
  }
};

// ------------------- 路网场景示例 -------------------
int main() {
  vector<vector<int>> cost_matrix = {{10, 20, 15}, {12, 18, 25}, {8, 16, 12}};

  HungarianAlgorithm ha(cost_matrix);
  // 兼容 C++11/C++14 的写法
  pair<vector<int>, int> result = ha.solve();
  vector<int> match_result = result.first;
  int total_cost = result.second;

  cout << "最优匹配方案（车辆→目标点）：" << endl;
  for (int i = 0; i < match_result.size(); ++i) {
    cout << "车辆" << i << " → 目标点" << match_result[i] << endl;
  }
  cout << "总路径时间：" << total_cost << "秒" << endl;

  return 0;
}
