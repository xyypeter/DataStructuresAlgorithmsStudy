//105贪心算法理论
// 当一个问题具有最优子结构性质时，可以使用动态规划法求解，但有时候使用贪心算法更加简单，更直接的求解问题
// 加入使用动态规划算法中的硬闭选择问题，使用贪心算法来解决，贪心算法总是做出在当前看来最好的选择，也就是说贪心算法并不从整体最优考虑
// 它所做出的选择知识在某种意义上的局部最优解，当然最终希望贪心算法得到的最终结果也是最优的。
//
//硬币问题: 
// 有1，3，5分面额的硬币，给定一个面值11，问组成给定面值所需要的最少的硬币数量是多少？？？
//
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int arr[] = { 1,3,5 };
    int length = sizeof(arr) / sizeof(arr[0]);
    int c = 11;
    //arr表示排序的起始地址（数组的起始迭代器）
    //arr + length表示排序的结束地址（数组最后一个元素的下一个位置）
    sort(arr, arr + length, [](int a, int b)->bool {return a > b; });
    
    int idx = 0;//5 3 1
    int cnt = 0;//记录硬币的个数
    while (c > 0) {
        if (c >= arr[idx]) {
            c -= arr[idx];
            cnt++;
        }else {
            idx++;
        }
    }
    cout << "硬币数量：" << cnt << endl;
    return 0;
}

//补充：匿名函数lambda表达式的知识点(可以将lambda简单理解为-----小函数的快速写法)
//1.基本结构
// [capture](parameters) -> return_type { body }
// 部分	                         意义
// []	                捕获外部变量的方式（叫“捕获列表”）
// (int a, int b)	           参数列表
// -> bool	                   返回类型
// {return a > b;}	            函数体
//
//2.什么时候使用lambda函数 
// 2.1 不想写完整的函数，只是临时定义一段逻辑。
// 2.2 只在一个地方用到的小函数，比如排序、过滤、遍历。
// 2.3 希望在函数中使用外部变量（捕获机制）
// 
//3.总结一句话：
// Lambda 表达式是一个轻量级“函数内小函数”，用于排序、查找、回调等操作，让代码更灵活、更简洁
// 
//