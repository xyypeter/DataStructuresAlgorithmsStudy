//105贪心算法理论
// 当一个问题具有最优子结构性质时，可以使用动态规划法求解，但有时候使用贪心算法更加简单，更直接的求解问题
// 加入使用动态规划算法中的硬闭选择问题，使用贪心算法来解决，贪心算法总是做出在当前看来最好的选择，也就是说贪心算法并不从整体最优考虑
// 它所做出的选择知识在某种意义上的局部最优解，当然最终希望贪心算法得到的最终结果也是最优的。
//
//背包问题: 
// 部分背包问题，有n个问题，第i个物体的重量为wi,价值为vi，在总重量不超过C的情况下让总价值尽量高，每一个物体都可以只取走一部分，
//价值和重量按比例计算，求最大总价值。 
// 
//
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Product {
    double getPrice() const {
        return v * 1.0 / w;
    }
    bool operator>(const Product& p) const {
        return getPrice() > p.getPrice();
    }
    int id;//物品的id
    int w; //物品的重量
    int v; //物品的价值
};

int main() {
    int w[] = { 8,6,4,2,5 };
    int v[] = { 6,4,7,8,6 };
    const int n = sizeof(w) / sizeof(w[0]);
    int c = 12;      //背包容量
    int x[n] = { 0 };//表示内容是否被选择的问题

    Product pros[n];
    for (int i = 0; i < n; ++i) {
        pros[i].id = i;
        pros[i].w = w[i];//当前物品的总重量
        pros[i].v = v[i];//当前物品的总价值
    }
    //按照物品的性价比降序排列
    sort(pros, pros + n, [](const Product& p1, const Product& p2)->bool {return p1 > p2; });

    //按照性价比高的往背包里面放，只考虑局部的最优解
    double bestv = 0.0;//记录背包的最大价值
    for (int i = 0; i < n; ++i) {
        if (pros[i].w <= c) {  //说明第i个物品可以装入背包
            bestv += pros[i].v;//选择当前重量的价值
            c -= pros[i].w;    //背包目标重量减去当前选择的重量
        }else {//说明第i个物品无法全部装入背包，按照剩余容量的比例装入物品的一部分
            bestv = bestv + pros[i].v * (c * 1.0 / pros[i].w);
            //pros[i].v：当前物品的总价值
            //pros[i].w：当前物品的总重量
            //c：当前背包剩余容量
            //c * 1.0 / pros[i].w：剩余容量占当前物品重量的比例，装入物品的比例
            //pros[i].v * (...)：当前物品装入部分后应获得的价值
            //bestv：最终累计得到的最大价值
            x[pros[i].id] = 1;
            break;
        }
        x[pros[i].id] = 1;
    }
    cout << "bestv:" << bestv << endl;
    for (int id : x) {
        cout << id << " ";
    }
    cout << endl;
    return 0;
}

