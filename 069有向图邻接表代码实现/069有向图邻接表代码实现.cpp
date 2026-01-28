#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <queue>
using namespace std;

//实现一个有向图的邻接表结构
class Digraph {
public:
    //从配置文件中读取顶点和边的信息，生成邻接表
    //使用 fgets 逐行读取文件内容。
    //1.每两行表示一个顶点及其邻接表：
    //2.第一行是顶点的名称（如 A）
    //3.第二行是该顶点的邻接顶点编号（如 2, 4, 5）
    void readFile(string filePath) {
        FILE* pf = fopen(filePath.c_str(), "r");
        if (pf == nullptr) {
            throw filePath + "not exists!";
        }
        //占用第0号位置,保证容器存储序号和图序号一致
        vertics.emplace_back("");
        while (!feof(pf)){
            char line[1024] = { 0 };
            fgets(line, 1024, pf);
            string linestr(line);// 增加一个节点信息(去除\n)
            vertics.emplace_back(linestr.substr(0, linestr.size() - 1));//将顶点名称存储到 vertics 中，去除换行符（\n）
            //处理邻接表,使用stroke分割第二行的内容,获取邻接顶点的编号
            fgets(line, 1024, pf);
            char* vertic_no = strtok(line, ",");
            //将邻接顶点编号存储到当前顶点的 adjList_ 中
            while (vertic_no != nullptr){
                int vex = atoi(vertic_no);
                if (vex > 0){//vex大于0的情况下才会生成节点
                    vertics.back().adjList_.emplace_back(vex);
                }
                vertic_no = strtok(nullptr, ",");
            }
        }
        fclose(pf);
    }
    //过程模拟如下:
    //读取第一组数据
    //  读取顶点名称：
    //      第一行：A。
    //      将 A 存储到 vertics 中，vertics 变为["", "A"]。
    //  读取邻接表：
    //      第二行：2, 4, 5。
    //      使用 strtok 分割，得到 2、4、5。
    //      将 2、4、5 存储到 vertics[1].adjList_ 中，adjList_ 变为[2, 4, 5]。
    //读取第二组数据
    //  读取顶点名称：
    //      第一行：B。
    //      将 B 存储到 vertics 中，vertics 变为["", "A", "B"]。
    //  读取邻接表：
    //      第二行：6。
    //      使用 strtok 分割，得到 6。
    //      将 6 存储到 vertics[2].adjList_ 中，adjList_ 变为[6]。
    //.......
    
     
    // 输出邻接表信息
    void show() const{
        for (int i = 1; i < vertics.size(); i++){
            cout << vertics[i].data_ << " : ";
            for (auto no : vertics[i].adjList_){
                cout << no << " ";
            }
            cout << endl;
        }
        cout << endl;
    }

private:
    //顶点类型
    struct Vertic {
        Vertic(string data) :data_(data) {}
        string data_;      //存储顶点的信息
        list<int> adjList_;//邻接链表结构
    };
private:
    vector<Vertic> vertics;//邻接表结构
};

int main()
{
    Digraph graph;
    graph.readFile("data.txt");
    graph.show();
    
    return 0;
}
