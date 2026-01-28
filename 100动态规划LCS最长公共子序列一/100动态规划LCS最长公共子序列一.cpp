//100动态规划LCS最长公共子序列一
//1.问题描述
//  LCS：求两个序列的最长公共子序列的长度   子串（连续的）
//  helloworld
//  hlweord
// 
//2.分治算法问题分析:假设现有两个序列 X:X1,X2...Xn 和 Y:Y1,Y2...Ym
//  2.1 如果出现 Xn==Ym 示例如下:
//      helloworld
//         hlweord
//      LCS(X[1...n],Y[1...m])=LCS(X[1...n-1],Y[1...m-1])
//  2.2 如果出现 Xn!=Ym 示例如下:   
//      helloworld
//         hlweorr
//      LCS(X[1...n],Y[1...m])=MAX{LCS(X[1...n],Y[1...m-1]),LCS(X[1...n-1],Y[1...m])}
//      子问题划分过程模拟
// 
//                                     helloworl
//                                    /    hlweo
//  helloworld     +1       helloworl/
//             ---------->                              ......存在子问题重复求解的过程(考虑动态规划,使用DP数组记录子问题的解)
//     hlweord                 hlweor\
//                                    \hellowor
//                                       hlweor
// 
//3.动态规划算法问题分析
//  3.1 状态
//      状态：给定的两个序列的LCS的长度
//  3.2 状态的转移方程
//      如果Xn == Ym
//      dp(X[1...n], Y[1...m]) = dp(X[1...n - 1], Y[1...m - 1]) + 1
//      如果Xn != Ym
//      dp(X[1...n], Y[1...m]) = max{ dp(X[1...n],Y[1...m - 1]) ,  dp(X[1...n - 1],Y[1...m]) }
//  3.3 dp[n][m] : n表示第一个串的长度   m表示第二个串的长度，n行m列元素的值，记录的就是这两个串的LCS长度
// 
//

//额外知识补充
//二维数组的初始化
//int** dp = nullptr;
//dp = new int* [static_cast<size_t>(n) + 1];
//for (int i = 0; i < n + 1; ++i) {
//    dp[i] = new int[static_cast<size_t>(m) + 1];
//    for (int j = 0; j < m + 1; ++j) {
//        dp[i][j] = -1;
//    }
//}
//释放内存
//for (int i = 0; i < n + 1; ++i) {
//    delete[] dp[i];
//}
//delete[] dp;
//
//上述内容冗余厉害建议使用下方写法
// 初始化 (n+1) x (m+1) 的二维数组，初始值为-1
// std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, -1));
// 不需要手动释放内存，vector会自动管理
//

#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
using namespace std;
static int cnt1 = 0; // 用于代码测试
static int cnt2 = 0; // 用于代码测试
string str1 = "helloworld";
string str2 = "hlweord";
int** dp = nullptr;  // 指向指针的指针，二维指针

//分治算法求解
int LCS01(string X, int n, string Y, int m) {
    //递归结束条件
    if (n < 0 || m < 0) {
        return 0;
    }
    cnt1++;
    if(X[n] == Y[m]) {
        return LCS01(X, n - 1, Y, m - 1) + 1;
    }else {
        int len1 = LCS01(X, n, Y, m - 1);
        int len2 = LCS01(X, n-1, Y, m);
        return max(len1, len2);
    }
}

//动态规划求解
int LCS02(string X, int n, string Y, int m) {
    //递归结束条件
    if (n < 0 || m < 0) {
        return 0;
    }
    if (dp[n][m] >= 0) {  // 查表，查子问题的解是否被求过
        return dp[n][m];
    }
    cnt2++;
    if (X[n] == Y[m]) {
        dp[n][m]= LCS02(X, n - 1, Y, m - 1) + 1;
        return dp[n][m];
    }
    else {
        int len1 = LCS02(X, n, Y, m - 1);
        int len2 = LCS02(X, n - 1, Y, m);
        if (len1 >= len2) {
            dp[n][m] = len1;
        }else {
            dp[n][m] = len2;
        }
        return dp[n][m];
    }
}

int main(){
    int n = str1.size();
    int m = str2.size();

    cout << "分治算法解法方案**************************************************************" << endl;
    int size1 = LCS01(str1, n - 1, str2, m - 1);
    cout << "分治算法结果输出" << size1 << endl;   //hlword
    cout << "分治算法递归次数输出" << cnt1 << endl;

    cout << "动态规划算法解法方案**********************************************************" << endl;
    dp = new int* [static_cast<size_t>(n) + 1];     // n行(需要取到末尾元素的下标,所以需要+1)
    //为 dp 分配了 n + 1 个指向 int 类型的指针，这就形成了二维数组的行
    for (int i = 0; i < n + 1; ++i) {
        dp[i] = new int[static_cast<size_t>(m) + 1];// m列
        //针对每一行，又分配了 m + 1 个 int 类型的元素，这样就构建出了二维数组的列
        for (int j = 0; j < m + 1; ++j) {
            dp[i][j] = -1;
        }
    }
    int size2 = LCS02(str1, n - 1, str2, m - 1);
    cout << "动态规划算法结果输出" << size2 << endl;   //hlword
    cout << "动态规划算法递归次数输出" << cnt2 << endl;

    // 释放内存
    for (int i = 0; i < n + 1; ++i) {
        delete[] dp[i];
    }
    delete[] dp;
    return 0;
}



