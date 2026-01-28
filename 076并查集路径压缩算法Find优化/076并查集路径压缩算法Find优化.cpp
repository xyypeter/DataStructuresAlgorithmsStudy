//
//并查集路径压缩算法优化
// 1.大多数情况下,在查询过程中只关心根节点是什么，并不关心这棵树的形态，因此在查询操作的时候将访问的每个节点
//   的父节点修改成树根，这样的方法叫做路径压缩
//   1.1 优化find
//   1.2 加权标记(本例子)
//       期望在并查集的构建过程中，进行集合合并的时候，尽量使合并后的集合树高度低一些，矮一些最好！！！
// 

#include <iostream>
using namespace std;

const int SIZE = 9;
int parent[SIZE];        // 记录每个节点的父节点(经过优化后记录树的根节点编号)

int find(int x) {
	int pos = x;   //非递归版本这样修改只能记录最后一个节点
	while (x != parent[x]) {
		x = parent[x];
	}
	parent[pos] = x;//非递归版本这样修改只能修改8这个顶点，不建议使用非递归版本
	return x;
}

//递归版本实现查询
int recursion_find(int x) {
	if (x == parent[x]) {
		return x;
	}
	//return recursion_find(parent[x]);
	
	// 优化如下
	// 把执行查询操作的时候将访问过的每个点的父节点修改成树根
	return parent[x] = recursion_find(parent[x]);//提高并查集的搜索效率
	//recursion_find执行以后，后面的查询效率非常好，但是美中不足的是，第一次执行recursion_find的效率不高
}

//并查集合并
//x和y原来不在一个集合中，才需要合并，如果已经在一个集中，则不需要合并
void merge(int x, int y) {
	x = recursion_find(x);
	y = recursion_find(y);
	if (x != y) {
		parent[x] = y;
	}
}

int main()
{
	// 数组初始化，存储当前节点自己的编号
	for (int i = 0; i < SIZE; i++) {
		parent[i] = i;
	}
	/*
     1 3
	 1 2
	 5 4
	 2 4
	 6 8
	 8 7
	*/
	// **************************************************
	int x, y;
	for (int i = 0; i < 6; i++) {
		cin >> x >> y;
		merge(x, y);
	}
	cout << (recursion_find(2) == recursion_find(7) ? "OK" : "NO") << endl;
}

