#include <iostream>
#include <vector>
#include <queue>
using namespace std;

using uint = unsigned int;
const uint INF = INT_MAX;

//迪杰斯特拉算法优化
//
int Dijkstra(vector<vector<uint>>& graph, int start, int end) {
	const int N = graph.size();
	// 存储各个顶点的最短路径(最小权值)
	vector<uint> dis(N, 0);
	vector<bool> use(N, false);

	//优化如下:使用小根堆寻找权值最小的顶点
    //pair<权值,顶点编号>
	// 定义小根堆
	priority_queue<pair<uint, int>, vector<pair<uint, int>>, greater<pair<uint, int>>> que;

	// 把start放入S集合--------true表示放入s集合，false表示放入u集合
	use[start] = true;
	// 初始化start到U集合其他顶点的权值
	for (int i = 0; i < N; i++) {
		dis[i] = graph[start][i];
		//把除start顶点的其它顶点全部放入U集合小根堆中
		if (i != start) {
			que.emplace(graph[start][i], i);
		}
	}

	// 循环处理U集合
	//for (int i = 1; i < N; i++) {
	while(!que.empty()){
		////以下部分不需要了
		////先从U集合中找到权值最小的顶点
		//int k = -1;//初始化下标为-1
		//int min = INF;
		//for (int j = 0; j < N; j++) {
		//	if (!use[j] && dis[j] < min) {
		//		//!use[j]表示U集合的顶点
		//		//dis[j] < min，表示U集合顶点权值小于min
		//		min = dis[j];
		//		k = j;//更新下标
		//	}
		//}
		//if (k == -1) {
		//	break;//表示U集合中的所有顶点路径权值都为INF,表示所有顶点无法到达
		//}
		auto pair = que.top();
		que.pop();
		if (pair.first == INF) {
			break;
		}
		int k = pair.second;
		int min = pair.first;
		// 元素重复跳出操作
		if (use[k])
			continue;
		// 将选出的顶点放入到S集合中
		use[k] = true;
		// 将U集合中的剩余顶点的权值信息更新一下
		for (int j = 0; j < N; j++) {
			if (!use[j] && min + graph[k][j] < dis[j]) {
				//!use[j]表示U集合的顶点
				//graph[k][j]表示K顶点到U集合顶点的路径权值
				dis[j] = min + graph[k][j];
				//由于无法对小根堆进行直接的遍历,所以只能重新添加
				que.emplace(dis[j], j);//可能存在重复添加操作，所以需要在上方添加--------元素重复跳出操作
			}
		}
	}
	// 测试打印
	for (int d : dis) {
		cout << d << " ";
	}
	cout << endl;
	return dis[end];
}

int main()
{
	//        5     3
	//     B-----D-----F
	//     | \   | \   |
	//    6| 2\  |3 \2 |5
	//     |   \ |   \ |
	//     A-----C-----E 
	//        3     4
	vector<vector<uint>> graph =
	{
		{0, 6, 3, INF, INF, INF},
		{6, 0, 2, 5, INF, INF},
		{3, 2, 0, 3, 4, INF},
		{INF, 5, 3, 0, 2, 3},
		{INF, INF, 4, 2, 0, 5},
		{INF, INF, INF, 3, 5, 0},
	};
	int distance = Dijkstra(graph, 0, 1);
	if (distance == INF) {
		cout << "不存在有效路径!" << endl;
	}
	else {
		cout << "distance:" << distance << endl;
	}
	return 0;
}

