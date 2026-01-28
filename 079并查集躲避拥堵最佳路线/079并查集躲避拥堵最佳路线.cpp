// 并查集躲避拥堵最佳路线
//题目描述
//    小明所在的城镇有m条路连接了n个区(n个区的编号在1~n的范围内)，每条大道将两个区相连接，每条大道有一个拥挤度。
//    小明想要开车从区去t区，请你帮他规划一条路线，使得经过道路的拥挤度的最大值最小。
//输入
//    第一行有四个用空格隔开的n，m，S，t，其含义见题目描述.
//    接下来m行，每行三个整数u，v，w，表示有一条大道连接区u和区v，且拥挤度为w.
//    两个区之间可能存在多条大道.
//数据规模与约定
//    对于30% 的数据，保证n≤10.
//    对于60% 的数据，保证n≤100.
//    对于100% 的数据，保证1≤n≤10 ^ 4，1≤m≤2×10 ^ 4，w≤10 ^ 4，1≤S，t≤n.且从S出发一定能到达t区
//输出
//    输出一行一个整数
//样例输入
//    3  3  1  3
//    1  2  2
//    2  3  1
//    1  3  3
// 
//
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Road{
	Road(int a, int b, int c):u(a), v(b), w(c){}
	int u;
	int v;
	int w;
};

const int SIZE = 10005;
int parent[SIZE];

int recursion_find(int x){
	if (x == parent[x])
		return x;
	return parent[x] = recursion_find(parent[x]);
}

void merge(int x, int y){
	x = recursion_find(x);
	y = recursion_find(y);
	if (x != y){
		parent[x] = y;
	}
}

int main(){
	// 先初始化parent数组
	for (int i = 0; i < SIZE; i++){
		parent[i] = i;
	}
	int n, m, s, t;
	cin >> n >> m >> s >> t;
	vector<Road> roads;
	int u, v, w;
	for (int i = 0; i < m; i++){
		cin >> u >> v >> w;
		roads.emplace_back(u, v, w);
	}
	sort(roads.begin(), roads.end(),
		[](auto& a, auto& b)->bool {
			return a.w < b.w;
		});

	for (int i = 0; i < roads.size(); i++){
		merge(roads[i].u, roads[i].v);
		// s和t区第一次有通路了
		if (recursion_find(s) == recursion_find(t)){
			cout << roads[i].w << endl;
			break;
		}
	}
	return 0;
}
