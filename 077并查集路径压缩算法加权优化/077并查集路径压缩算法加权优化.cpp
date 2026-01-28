//并查集路径压缩算法优化
// 1.大多数情况下,在查询过程中只关心根节点是什么，并不关心这棵树的形态，因此在查询操作的时候将访问的每个节点
//   的父节点修改成树根，这样的方法叫做路径压缩
//   1.1 优化find
//   1.2 加权标记(本例子)
//       背景:recursion_find执行以后，后面的查询效率非常好，但是美中不足的是，第一次执行recursion_find的效率不高
// 
//

#include <iostream>
using namespace std;

const int SIZE = 9;
int parent[SIZE];        // 记录每个节点的父节点(经过优化后记录树的根节点编号)
int UnionFind_rank[SIZE];// 记录节点的---并查集层高

//递归版本实现查询
int recursion_find(int x) {
	if (x == parent[x]) {
		return x;
	}
	return parent[x] = recursion_find(parent[x]);
}

//并查集合并
void merge(int x, int y) {
	x = recursion_find(x);
	y = recursion_find(y);
	if (x != y) {//只有当x和y 所在集合的根节点不同时，才需要进行合并操作
		if (UnionFind_rank[x] > UnionFind_rank[y]) {//x 所在树的高度大于 y 所在树的高度
			parent[y] = x;//将 y 所在树的根节点的父节点设置为 x，合并后 X 所在树的高度不变
		}else {
			if (UnionFind_rank[x] == UnionFind_rank[y]) {
				UnionFind_rank[y]++;//y作为合并以后集合树的根，rank值需要+1,因为合并后 y 所在树的高度会增加一层
			}
			parent[x] = y;//直接将 x 所在树的根节点的父节点设置为 y，合并后 y 所在树的高度不变
		}
	}
}

int main()
{
	// 数组初始化，存储当前节点自己的编号
	for (int i = 0; i < SIZE; i++) {
		parent[i] = i;
		UnionFind_rank[i] = 1;
	}
	/*
	 1 3
	 1 2
	 5 4
	 2 4
	 6 8
	 8 7
	*/
	int x, y;
	for (int i = 0; i < 6; i++) {
		cin >> x >> y;
		merge(x, y);
	}
	cout << (recursion_find(2) == recursion_find(7) ? "OK" : "NO") << endl;
}

