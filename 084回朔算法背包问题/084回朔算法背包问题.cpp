//0-1背包问题:
//  有一组物品，其重量分别是:w1,w2,...wn，其价值分别是v1,v2,...,vn，现在有一个背包，其容量是C，
//  问怎么把物品装入背包，能够使背包的价值最大化？
//
//
#include <iostream>
#include <cmath>
#include <vector>
using namespace std;

int w[] = { 12,5,8,9,6 };  // 物品的重量
int v[] = { 9,2,4,7,8 };   // 物品的价值
const int length = sizeof(w) / sizeof(w[0]);
vector<int> x;     // 选择的物品
vector<int> bestx; // 记录最优选择的物品
int c = 20;        // 背包的容量
int cw = 0;        // 已选择物品的重量
int cv = 0;        // 已选择物品的价值
int bestv = 0;     // 记录装入背包的物品最大价值
int r = 0;         // 未处理物品的总价值

void func(int i) {
    if (i == length) {
        //记录装入背包物品的最大价值
        if (bestv < cv) {
            bestv = cv;
            bestx = x;//记录最有选择的物品
        }
    }else {
        // 把第 i 个物品的价值从 r 中减去，表示该物品进入处理阶段
        r -= v[i];

        //此处可以进行左树枝的剪枝操作----表示已选择的物品重量+即将选择的物品重量<=背包的容量
        if (cw + w[i] <= c) {
            cw += w[i];
            cv += v[i];
            x.push_back(w[i]);
            func(i + 1);
            //以上部分表示从父节点进入左孩子
            cw -= w[i];
            cv -= v[i];
            x.pop_back();
            //38~40表示回朔到父节点
        }
        //此处可以进行右树枝的剪枝操作----已选择物品的价值+[i+1,i+2.....i+n]的总价值>bestv
        if (cv + r > bestv) {
            func(i + 1);
        }
        //44~46表示，父节点进入右节点

        // 把第 i 个物品的价值加回到 r 中，恢复到处理第 i 个物品之前的状态
        r += v[i];
    }
}


int main()
{
    for (int value : v) {
        r += value;
    }
    func(0);
    for (int w : bestx){
        cout << w << " ";
    }
    cout << endl;
    cout << "bestv:" << bestv << endl;

    return 0;
}

