#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <queue>
using namespace std;

class Digraph {
public:
    void readFile(string filePath) {
        FILE* pf = fopen(filePath.c_str(), "r");
        if (pf == nullptr) {
            throw filePath + "not exists!";
        }
        vertics.emplace_back("");
        while (!feof(pf)) {
            char line[1024] = { 0 };
            fgets(line, 1024, pf);
            string linestr(line);
            vertics.emplace_back(linestr.substr(0, linestr.size() - 1));
            fgets(line, 1024, pf);
            char* vertic_no = strtok(line, ",");
            while (vertic_no != nullptr) {
                int vex = atoi(vertic_no);
                if (vex > 0) {
                    vertics.back().adjList_.emplace_back(vex);
                }
                vertic_no = strtok(nullptr, ",");
            }
        }
        fclose(pf);
    }
    void show() const {
        for (int i = 1; i < vertics.size(); i++) {
            cout << vertics[i].data_ << ":";
            for (auto no : vertics[i].adjList_) {
                cout << no << " ";
            }
            cout << endl;
        }
        cout << endl;
    }
    //图的深度优先遍历
    //    核心思想是从一个起始顶点开始，沿着一条路径尽可能深地访问图中的顶点，直到无法继续为止，然后回溯并尝试其他路径
    void dfs() {
        vector<bool> visited(vertics.size(), false);
        //vertics.size()：表示 visited 这个动态数组的初始大小
        //false：表示动态数组中每个元素的初始值
        dfs(1, visited);// 从顶点 1 开始遍历
        cout << endl;
    }
    //邻接表如下
    //索引  顶点  邻接表
    // 0	""   []
    // 1	A    [2, 4, 5]
    // 2	B    [6]
    // 3	C    [2, 4]
    // 4	D    [3, 8]
    // 5	E    [8]
    // 6	F    [7, 9]
    // 7	G    [2, 3]
    // 8	H    []
    // 9	I    [8]
    //调用 dfs() 函数后，遍历过程如下：
    //1.从顶点 1（A）开始：
    //  1.1 访问 A，标记为已访问
    //  1.2 递归访问 A 的邻接顶点 2（B）
    //2.访问顶点 2（B）：
    //  2.1 访问 B，标记为已访问
    //  2.2 递归访问 B 的邻接顶点 6（F）
    //3.访问顶点 6（F）：
    //  3.1 访问 F，标记为已访问
    //  3.2 递归访问 F 的邻接顶点 7（G）和 9（I）
    //4.访问顶点 7（G）：
    //  4.1 访问 G，标记为已访问
    //  4.2 递归访问 G 的邻接顶点 2（B）和 3（C）
    //  4.3 B已被访问，跳过。
    //5.访问顶点 3（C）：
    //  5.1 访问 C，标记为已访问
    //  5.2 递归访问 C 的邻接顶点 2（B）和 4（D）
    //  5.3 B已被访问，跳过
    //6.访问顶点 4（D）：
    //  6.1 访问 D，标记为已访问
    //  6.2 递归访问 D 的邻接顶点 3（C）和 8（H）
    //  6.3 C 已被访问，跳过
    //7.访问 8（H）：
    //  7.1 访问 H，标记为已访问
    //  7.2 H没有邻接顶点，回溯
    //8.回溯到顶点 4（D）：
    //  8.1 D的邻接顶点已全部访问，回溯
    //9.回溯到顶点 3（C）：
    //  9.1 C的邻接顶点已全部访问，回溯
    //10.回溯到顶点 7（G）：
    //   10.1 G的邻接顶点已全部访问，回溯
    //11.回溯到顶点 6（F）：
    //   11.1 访问F的下一个邻接顶点9(I）
    //12.访问顶点 9（I）：
    //   12.1 访问 I，标记为已访问
    //   12.2 递归访问 I 的邻接顶点 8（H）
    //   12.3 H已被访问，跳过
    //13.回溯到顶点 6（F）：
    //   13.1 F的邻接顶点已全部访问，回溯
    //14.回溯到顶点 2（B）：
    //   14.1 B的邻接顶点已全部访问，回溯
    //15.回溯到顶点 1（A）：
    //   15.1 访问 A 的下一个邻接顶点 4（D），D 已被访问，跳过
    //   15.2 访问 A 的下一个邻接顶点 5（E）
    //16.访问顶点 5（E）：
    //   16.1 访问 E，标记为已访问。
    //   16.2 递归访问 E 的邻接顶点 8（H）
    //   16.3  H 已被访问，跳过。
    //17.回溯到顶点 1（A）：
    //   17.1 A的邻接顶点已全部访问，遍历结束

    //广度优先遍历(类似于二叉树的层序遍历)
    void bfs() {
        vector<bool> visited(vertics.size(), false);
        queue<int> que;
        que.push(1);
        visited[1] = true;
        while (!que.empty()) {
            int cur_no = que.front();
            que.pop();
            cout << vertics[cur_no].data_ << " ";
            for (auto no : vertics[cur_no].adjList_) {
                if (!visited[no]) {
                    que.push(no);
                    visited[no] = true;
                }
            }
        }
        cout << endl;
    }

    //求不带权值的最短路径问题(默认从一个节点到另一个节点时间相等)------广度优先遍历
    //start:起始顶点
    //end:结束顶点
    //相对广度优先遍历,增加了遍历关系的记录
    //假设有以下的图结构
    //    0 -- 1 -- 2
    //    |    |
    //    3 -- 4
    //    节点 0 的邻接节点：1, 3
    //    节点 1 的邻接节点：0, 2, 4
    //    节点 2 的邻接节点：1
    //    节点 3 的邻接节点：0, 4
    //    节点 4 的邻接节点：1, 3
    //假设调用shortPath(0, 4)，即从节点 0 出发，找到节点 4 的最短路径
    //    1.初始化
    //      1.1 visited = [false, false, false, false, false](所有节点未被访问)
    //      1.2 que = [0]（起始节点 0 加入队列）
    //      1.3 path = [0, 0, 0, 0, 0]（初始时，所有节点的前驱节点为 0）
    //    2.第一次循环
    //      2.1 出队列中的节点 0
    //      2.2 遍历节点 0 的邻接节点 1 和 3
    //          2.2.1 对于节点 1
    //                visited[1] = false，将其加入队列 que = [1]
    //                标记 visited[1] = true
    //                记录 path[1] = 0（节点 1 是从节点 0 访问过来的）
    //          2.2.2 对于节点 3：
    //                visited[3] = false，将其加入队列 que = [1, 3]
    //                标记 visited[3] = true。
    //                记录 path[3] = 0（节点 3 是从节点 0 访问过来的）
    //    3.第二次循环
    //      3.1 取出队列中的节点 1
    //      3.2 遍历节点 1 的邻接节点 0, 2, 4：
    //          3.2.1 对于节点 0：
    //                visited[0] = true，跳过
    //          3.2.2 对于节点 2：
    //                visited[2] = false，将其加入队列 que = [3, 2]
    //                标记 visited[2] = true。
    //                记录 path[2] = 1(节点 2 是从节点 1 访问过来的)
    //          3.3.3 对于节点 4：
    //                visited[4] = false，将其加入队列 que = [3, 2, 4]。
    //                标记 visited[4] = true。
    //                记录 path[4] = 1（节点 4 是从节点 1 访问过来的）
    //    4.第三次循环
    //      4.1 取出队列中的节点 3。
    //      4.2 遍历节点 3 的邻接节点 0, 4：
    //          4.2.1 对于节点 0：
    //                visited[0] = true，跳过
    //          4.2.2 对于节点 4：
    //                visited[4] = true，跳过
    //    5.第四次循环
    //      5.1 取出队列中的节点 2
    //      5.2 遍历节点 2 的邻接节点 1
    //          5.2.1 对于节点 1
    //                visited[1] = true，跳过
    //    6.第五次循环
    //      6.1 取出队列中的节点 4
    //      6.2 发现 cur_no == end(4 == 4),跳出循环
    // 
    //path 数组的最终状态:path = [0, 0, 1, 0, 1]
    //    path[0] = 0：节点 0 是起始节点，没有前驱节点
    //    path[1] = 0：节点 1 是从节点 0 访问过来的
    //    path[2] = 1：节点 2 是从节点 1 访问过来的
    //    path[3] = 0：节点 3 是从节点 0 访问过来的
    //    path[4] = 1：节点 4 是从节点 1 访问过来的
    // 
    //回朔路径: 
    //    通过 path 数组，我们可以从目标节点 4 回溯到起始节点 0
    //    1.path[4] = 1：节点 4 是从节点 1 访问过来的
    //    2.path[1] = 0：节点 1 是从节点 0 访问过来的
    //    3.path[0] = 0：回溯到起始节点 0
    //    因此，从节点0到节点4的最短路径是:0->1->4
    //showPath函数的执行
    //    1. 调用 showPath(4, path)：
    //    2. end = 4，输出节点 4 的数据。
    //    3. 递归调用 showPath(path[4], path)，即 showPath(1, path)。
    //    4. end = 1，输出节点 1 的数据。
    //    5. 递归调用 showPath(path[1], path)，即 showPath(0, path)。
    //    6.end = 0，输出节点 0 的数据。
    //    7. 递归调用 showPath(path[0], path)，即 showPath(0, path)。
    //    8. 满足 end == 0，返回
    void shortPath(int start, int end) {
        vector<bool> visited(vertics.size(), false);
        queue<int> que;
        que.push(start);
        vector<int> path(vertics.size(), 0);
        visited[start] = true;

        while (!que.empty()) {
            int cur_no = que.front();
            if (cur_no == end) {
                break;//此处为找到末尾节点
            }
            que.pop();
            for (auto no : vertics[cur_no].adjList_) {
                if (!visited[no]) {
                    que.push(no);
                    visited[no] = true;
                    //表示节点是从cur_no访问过来的
                    path[no] = cur_no;
                }
            }
        }
        if (!que.empty()) {
            showPath(end, path);
        }else {
            cout << "不存在" << endl;
        }
        cout << endl;
    }
private:
    struct Vertic {
        Vertic(string data) :data_(data) {}
        string data_;      //存储顶点的信息   
        list<int> adjList_;//邻接表结构
    };
    //图的深度遍历
    void dfs(int start, vector<bool>& visited) {
        // 该start顶点已经遍历过了
        if (visited[start]) {
            return;//递归终止条件
        }
        cout << vertics[start].data_ << " ";
        visited[start] = true;
        // 递归遍历下一层节点
        for (auto no : vertics[start].adjList_) {
            dfs(no, visited);
        }
    }
    //输出最短路径信息
    void showPath(int end, vector<int>& path) {
        if (end == 0)//已经回朔到起始节点了
            return;
        showPath(path[end], path);
        cout << vertics[end].data_ << " ";
    }
private:
    vector<Vertic> vertics;//邻接表结构
};

int main()
{
    Digraph graph;
    graph.readFile("data.txt");
    graph.show();
    graph.dfs();
    graph.bfs();
    graph.shortPath(1, 8);
    return 0;
}
