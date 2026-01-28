#include <iostream>
#include <vector>
using namespace std;

using uint = unsigned int;
const uint INF = INT_MAX;

//        5     3
//     B-----D-----F
//     | \   | \   |
//    6| 2\  |3 \2 |5
//     |   \ |   \ |
//     A-----C-----E 
//        3     4
//   A     B    C     D    E    F
// A 0,    6,   3,   INF, INF, INF
// B 6,    0,   2,   5,   INF, INF
// C 3,    2,   0,   3,   4,   INF
// D INF,  5,   3,   0,   2,   3
// E INF,  INF, 4,   2,   0,   5
// F INF,  INF, INF, 3,   5,   0
// 
// 1.将节点A家加入进来，空间复杂度为O(1)
// 2.以B行为例
//       A     B    C    D     E　  F
//   B   6,    0,   2,   5,   INF, INF
// B->C->2    尝试B->A->C(B->A=6 A->C=3,二者相加=9，所以不需要变化)
// 其余内容类似，加入了第K个顶点 dis[i][j]=min{dis[i][j],dis[i][k]+dis[k][j]} 
// 
// 多源最短路径算法-Floyd算法
//     Floyd算法又称插点法，是一种利用动态规划的思想寻找给定的加权图中多源点之间最短路径的算法，主要思想是:
//     1.从第一个点到第n个点依次加入图中，每个点加入后进行试探是否有路径长度被更改，具体方法为遍历图中每一个节点(i,j双重循环)
//       判断每一个点对距离是否因为加入的点而发生最小距离变化，如果发生变化，更新两点(i,j)的距离
//     2.重复上述直到最后插点试探完成
//     3.其中更新距离的状态转移方程为:dis[i][j]=min{dis[i][j],dis[i][k]+dis[k][j]} 
//       3.1 dis[i][j]意思可以理解为x到y的最短路径
//       3.2 dis[i][k]为i到k的最短路径
//       3.3 dis[k][j]为k到j的最短路径
// 
// 
//

int main()
{
	vector<vector<uint>> graph =
	{
		{0, 6, 3, INF, INF, INF},
		{6, 0, 2, 5, INF, INF},
		{3, 2, 0, 3, 4, INF},
		{INF, 5, 3, 0, 2, 3},
		{INF, INF, 4, 2, 0, 5},
		{INF, INF, INF, 3, 5, 0},
	};
	//一次将每一顶点加入
	for (int k = 0; k < graph.size(); k++) {
	    //需要遍历邻接矩阵
		for (int i = 0; i < graph.size(); i++) {
			for (int j = 0; j < graph.size(); j++) {
				graph[i][j] = min(graph[i][j], graph[i][k] + graph[k][j]);
			}
		}
	}
	//内容的遍历
	for (auto line : graph) {
		for (auto dis : line) {
			cout << dis << " ";
		}
		cout << endl;
	}
    return 0;
}

