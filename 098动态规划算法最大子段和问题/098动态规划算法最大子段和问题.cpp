//098动态规划算法最大子段和问题
//1.问题描述
//  给定n个整数(可能为复数)组成的序列a[1]、a[2]...a[n]求该序列的最大字段和
//  如：a[i]+a[i+1]+...a[j]的子段和的最大值，当所给的整数均为负数时定义字段和为0
//     如果序列中全部是负数则最大子段和为0，依此定义，所求的最优解为Max{0,a[i],a[i+1]+....a[j]}  1<=i<=j<=n
//  输入: -2 ,11,-4,13,-5,-2
//  输出：20
// 
//2.动态规划分析
//  2.1 状态分析
//      dp[i] 以第i个元素结尾的子段，和的值
//  2.2 状态转移方程分析
//      dp[0] = val < 0 ? 0 : val;  0
//      dp[1] = ar[1] + dp[0] = 11
//      dp[2] = ar[2] + dp[1] = -4 + 11 = 7
//      dp[3] = ar[3] + dp[2] = 13 + 7 = 20
//      ...
//      dp[i] = ar[i] + dp[i - 1]   i > 0  i == 0子段和认为是已知的
//

#include <iostream>
#include <algorithm>
using namespace std;

int main()
{
    int arr[] = { -2,11,-4,13,-5,-2 };
    const int n = sizeof(arr) / sizeof(arr[0]);
    int dp[n] = { 0 };
    dp[0] = arr[0] < 0 ? 0 : arr[0];
    int maxval = dp[0];
    for (int i = 1; i < n; ++i) {
        dp[i] = arr[i] + dp[i - 1];
        if (dp[i] < 0) {
            dp[i] = 0;
        }
        if (dp[i] > maxval) {
            maxval = dp[i];
        }
    }
    cout << maxval << endl;
    return 0;
}

