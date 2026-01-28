#include <iostream>
#include <vector>
#include <string>
using namespace std;

static int cnt2 = 0; // 用于代码测试
string str1 = "helloworld";
string str2 = "hlweord";

vector<vector<int>> dp;//声明了一个二维动态数组（向量）记录LCS

vector<vector<int>> path;//记录最长子序列

int LCS02(string X, int n, string Y, int m) {
    if (n < 0 || m < 0) {
        return 0;
    }
    if (dp[n][m] >= 0) {
        return dp[n][m];
    }
    cnt2++;
    if (X[n] == Y[m]) {
        dp[n][m] = LCS02(X, n - 1, Y, m - 1) + 1;
        path[n][m] = 1;  // n,m  => n-1,m-1  对角线
    }else {
        int len1 = LCS02(X, n, Y, m - 1);
        int len2 = LCS02(X, n - 1, Y, m);
        if (len1 >= len2) {
            dp[n][m] = len1;
            path[n][m] = 2;
        }else {
            dp[n][m] = len2;
            path[n][m] = 3;
        }
    }
    return dp[n][m];
}

//打印最长公共子序列
void backStrace(string str1, int n, int m) {
    if (n < 0 || m < 0) {
        return;
    }
    if (path[n][m] == 1) {//表示对应元素是相等的
        backStrace(str1, n - 1, m - 1);//向对角线递归
        cout << str1[n];
    }else {
        if (path[n][m] == 2) {
            backStrace(str1, n, m - 1);//向左递归
        }else {
            backStrace(str1, n - 1, m);//向上递归
        }
    }
}

int main() {
    int n = str1.size();
    int m = str2.size();
    cout << "动态规划算法解法方案**********************************************************" << endl;
    // 使用vector初始化
    dp.resize(n, vector<int>(m, -1));
    path.resize(n, vector<int>(m, 0));
    //1.调整外层 vector 的大小为 n（即 dp 有 n 行）
    //2.对每一行，初始化一个大小为 m 的 vector<int>，并填充 -1
    //3.vector<int>(m, -1)创建一个大小为m的 vector，所有元素初始化为 -1,vector<int>(5, -1) 会生成 {-1, -1, -1, -1, -1}
    //4.dp.resize(n, ...)
    //  4.1 调整 dp 的大小为 n 行，如果 dp 原本的行数少于 n，则新增的行会用 vector<int>(m, -1) 初始化（即每行有 m 个 -1）
    //  4.2 如果 dp 原本的行数多于 n，则多余的行会被丢弃
    //
    int size2 = LCS02(str1, n - 1, str2, m - 1);
    cout << "动态规划算法结果输出: " << size2 << endl;   // hlword
    cout << "动态规划算法递归次数输出: " << cnt2 << endl;
    // 正确打印dp数组
    cout << "打印DP数组" << endl;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cout << dp[i][j] << " ";
        }
        cout << endl;
    }
    //     h  l  w  e  o  r  d
    // h   1  1  1 -1 -1 -1 -1
    // e   1  1  1  2 -1 -1 -1
    // l   1  2  2  2 -1 -1 -1
    // l   1  2  2  2 -1 -1 -1
    // o   1  2  2  2 -1 -1 -1
    // w   1  2  3  3 -1 -1 -1
    // o   1  2  3  3  4 -1 -1
    // r   1  2  3  3  4  5 -1
    // l  -1  2  3  3  4  5 -1
    // d  -1 -1 -1 -1 -1 -1  6
    //
    
    cout << "打印path数组" << endl;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cout << path[i][j] << " ";
        }
        cout << endl;
    }
    //     h  l  w  e  o  r  d
    // h   1  2  2  0  0  0  0
    //     |
    // e   3  2  2  1  0  0  0
    //     |
    // l   3  1  2  2  0  0  0
    //       \
    // l   3  1  2  2  0  0  0
    //        |
    // o   3  3  2  2  0  0  0
    //          \
    // w   3  3  1- 2  0  0  0
    //                \  
    // o   3  3  3  2  1  0  0
    //                   \
    // r   3  3  3  2  3  1  0
    //                    |    
    // l   0  1  3  2  3  3  0
    //                      \
    // d   0  0  0  0  0  0  1
    //
    //对角线的地方是两个字符串是字符相等的位置
  
    cout << "打印最长子序列:";
    backStrace(str1, n - 1, m - 1);
    return 0;
}