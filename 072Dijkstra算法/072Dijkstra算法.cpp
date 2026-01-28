//Dijkstra算法(迪杰斯特拉算法)
//    1.典型的单源最短路径算法,用于计算一个节点到其他所有节点的最短路径，主要的特点是以起始点为中心向外层扩展，直到
//      扩展到终点为止
//    2.举例无向加权图如下:
//        5     3
//     B-----D-----F
//     | \   | \   |
//    6| 2\  |3 \2 |5
//     |   \ |   \ |
//     A-----C-----E 
//        3     4
//      每一次从U集合中选出权值最小的顶点，放入S集合加入S集合后，需要更新U集合中剩余顶点的权值信息(dis[i]>min+graph[k][i])
//      2.1集合首次初始化如下
//         S集合: 
//              A-0
//              C-3
//         U集合:
//              B-6
//              D-INF
//              E-INF
//              F-INF
//         
//      2.2集合第二次变化如下
//         S集合: 
//              A-0
//              C-3
//              B-6变化为5(3+2)
//         U集合:
//              D-INF变为6
//              E-INF变为7
//              F-INF保持不变，因为（3+INF）依然为INF
//      ......继续循环更新，重复上述步骤，直至U集合为空，即完成   
//      最终结果为
//              A-0
//              C-3
//              B-5
//              D-6
//              E-7
//              F-9
//     
//    3.思考Dijkstra算法能否处理，负权值的最短路径问题？
//      无法处理负权边,详细举例如下
//                                A
//                               / \
//                             6/   \4
//                             /     \
//                            C-------B
//                               -3
//      S集合初始为: A-0
//      U集合初始为: B-4  C-6
//      更新集合，将B放入S集合后:
//      S集合初始为: A-0,B-4
//      U集合初始为: C-6更新为1(因为A->B=4 B->C=-3，4+(-3)=1)
//      更新集合，将C放入S集合后:
//      S集合初始为: A-0,B-4,C-1
//      但是此时出现了问题，B无法被更新，因为A->B=6,C->B=-3，6+(-3)=3<4,所以出现问题
//
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

using uint = unsigned int;
const uint INF = INT_MAX;

//迪杰斯特拉算法接口
// start:起点
// end:终点
int Dijkstra(vector<vector<uint>>& graph, int start, int end) {
	const int N = graph.size();
	// 存储各个顶点的最短路径(最小权值)
	vector<uint> dis(N, 0);
	vector<bool> use(N, false);
	// 把start放入S集合--------true表示放入s集合，false表示放入u集合
	use[start] = true;
	// 初始化start到U集合其他顶点的权值
	for (int i = 0; i < N; i++) {
		dis[i] = graph[start][i];
	}
	// 循环处理U集合
	for (int i = 1; i < N; i++) {//O(N)
	    //先从U集合中找到权值最小的顶点
		int k = -1;//初始化下标为-1
		int min = INF;
		for (int j = 0; j < N; j++) {//O(N)
			if (!use[j] && dis[j] < min) {
			    //!use[j]表示U集合的顶点
				//dis[j] < min，表示U集合顶点权值小于min
				min = dis[j];
				k = j;//更新下标
			}
		}
		if (k == -1) {
			break;//表示U集合中的所有顶点路径权值都为INF,表示所有顶点无法到达
		}
		// 将选出的顶点放入到S集合中
		use[k] = true;
		// 将U集合中的剩余顶点的权值信息更新一下
		for (int j = 0; j < N; j++) {
			if (!use[j] && min + graph[k][j] < dis[j]) {
			    //!use[j]表示U集合的顶点
				//graph[k][j]表示K顶点到U集合顶点的路径权值
				dis[j] = min + graph[k][j];
			}
		}
	}
	// 测试打印
	for (int d : dis){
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
	if (distance == INF){
		cout << "不存在有效路径!" << endl;
	}else{
		cout << "distance:" << distance << endl;
	}
	return 0;
}


