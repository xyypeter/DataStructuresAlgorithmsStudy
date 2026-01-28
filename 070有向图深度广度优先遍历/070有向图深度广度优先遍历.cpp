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
    void dfs(){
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
        for (auto no : vertics[start].adjList_){
            dfs(no, visited);
        }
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
    return 0;
}
