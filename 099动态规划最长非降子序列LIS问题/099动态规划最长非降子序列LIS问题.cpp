//099动态规划最长非降子序列LIS问题
//1.问题描述
//  LIS问题：求序列的最长非降（后面的元素大于等于前一个元素的值）子序列的长度
//  示例序列为:5 3 4 1 8 7 9
//  非将子序列: 3 4,   1 8,   7 9,   3 4 8,   8 7 9,   3 4 8 9  
// 
//2.动态规划分析
//  2.1 状态分析
//      dp[i] 以第i个元素结尾的非降子序列的长度
//  2.2 状态转移方程
//      条件：ar[j] <= ar[i]  j号位元素和i号位元素才能构成非降子序列
//      dp[0] = 1(本身)
//      dp[1] = max{ 1, 1 + dp[0] }  判断是否满足 ar[0] <= ar[1]   所以最终的结果  = 1(本身)
// 
//      dp[2] = max{ 1, 1+dp[0], 1 + dp[1] }  
//      判断 ar[0] <= ar[2]  不满足删除 1+dp[0]
//      判断 ar[1] <= ar[2]  满足留下，，，最终结果如下
//      dp[2] = max{ 1, 1 + dp[1] }   ar[1] <= ar[2] = 2
//      ...
//      dp[i] = max{ 1, 1 + dp[j] }  
// 
//

#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

// 方法1：动态规划解法 O(n²)
//int findLNDS_DP(int arr[], const int n) {
//    //int dp[n] = { 0 };
//    //上述31行代码存在问题，显示表达式必须含有常量值？原因分析如下:
//    1.在标准 C++ 中，数组的大小必须是编译时常量（constant expression），而 n 虽然被声明为 const int，
//      但它仍然不是一个编译时常量（它只是一个运行时常量
//    2.上述问题的解决办法
//      2.1 使用 std::vector(下方代码)
//      2.2 使用动态分配的数组
//          //int findLNDS_DP(int arr[], const int n) {
//          //int* dp = new int[n](); // 动态分配并初始化为0
//          //int maxval = 0;
//          ////... 其余代码保持不变
//          //delete[] dp; // 记得释放内存
//          //return maxval;
//          //}
//      2.3 如果确实知道大小，可以使用固定大小数组
//          //constexpr int MAX_SIZE = 100; // 假设最大大小
//          //int findLNDS_DP(int arr[], const int n) {
//          //int dp[MAX_SIZE] = { 0 }; // 使用足够大的固定大小数组
//          //int maxval = 0;
//          //// ... 其余代码保持不变 ...
//          //return maxval;
//          //}
// 
//    //记录全局最大值
//    int maxval = 0;
//    //外循环处理每一个数组元素
//    for (int i = 0; i < n; ++i) {
//        //初始化为1，因为每个元素本身构成长度为1的子序列
//        dp[i] = 1;
//        //内层循环：检查arr[i]之前的所有元素
//        for (int j = 0; j < i; ++j) {
//            //如果前一个元素arr[j] <= 当前元素arr[i] 且 dp[j]对应的子序列长度+1大于当前dp[i]的值
//            if (arr[j] <= arr[i] && 1 + dp[j] > dp[i]) {
//                //更新dp[i]为更长的子序列长度
//                dp[i] = 1 + dp[j];
//            }
//        }
//        //更新全局最大值
//        if (dp[i] > maxval) {
//            maxval = dp[i];
//        }
//    }
//    return maxval;
//}

// 方法1：动态规划解法 O(n²)
// 参数：arr - 输入数组，n - 数组长度
// 返回值：最长非递减子序列的长度
int findLNDS_DP(int arr[], const int n) {
    // dp数组：dp[i]表示以arr[i]结尾的最长非递减子序列长度
    // 初始化为1，因为每个元素本身就是一个长度为1的子序列
    vector<int> dp(n, 1);

    int maxval = 0; // 记录全局最大值

    // 外层循环：遍历每个元素
    for (int i = 0; i < n; ++i) {
        // 内层循环：检查arr[i]之前的所有元素
        for (int j = 0; j < i; ++j) {
            // 如果前一个元素不大于当前元素
            if (arr[j] <= arr[i]) {
                // 更新dp[i]为更大的值：保持当前值或dp[j]+1
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
        // 更新全局最大值
        maxval = max(maxval, dp[i]);
    }
    return maxval;
}

//方法2：修正后的朴素双重循环解法 O(n²)
//参数：arr - 输入数组，n - 数组长度
//返回值：最长非递减子序列的长度
//朴素解法不一定找到最优解，当外层循环定义到3，内存循环找到4，找到比4大的8，找到比8大的10，最终结果3-4-8-10，但是实际3-4-6-7-10最长
int findLNDS_Naive(int arr[], int n) {
    int maxlen = 0; // 记录最大长度
    // 外层循环：以每个元素作为子序列起点
    for (int i = 0; i < n; ++i) {
        int current = arr[i]; // 当前子序列的最后一个元素值
        int count = 1;        // 当前子序列长度（至少为1）
        // 内层循环：向后查找不小于current的元素
        for (int j = i + 1; j < n; ++j) {
            if (arr[j] >= current) {
                current = arr[j]; // 更新子序列最后一个元素值
                count++;          // 增加子序列长度
            }
        }
        // 更新最大长度
        maxlen = max(maxlen, count);
        // 提前终止条件：剩余元素不可能超过当前最大值
        if (maxlen >= n - i) break;
    }
    return maxlen;
}

int main() {
    int arr[] = { 5,3,4,1,8,6,7,10 };
    const int n = sizeof(arr) / sizeof(arr[0]);

    cout << "DP 方法结果: " << findLNDS_DP(arr, n) << endl;      // 输出5
    cout << "朴素方法结果: " << findLNDS_Naive(arr, n) << endl;  // 输出4

    return 0;
}
