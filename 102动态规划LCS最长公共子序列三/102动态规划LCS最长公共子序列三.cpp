// 102动态规划LCS最长公共子序列三 : 非递归(注意下标的问题)
#include <iostream>
#include <vector>
#include <string>
using namespace std;

static int cnt3 = 0; // 用于代码测试
string str1 = "helloworld";
string str2 = "hlweord";
vector<vector<int>> dp;//声明了一个二维动态数组（向量）记录LCS
vector<vector<int>> path;//记录最长子序列

int LCS03(string X, int i, string Y, int j) {
    for (int n = 1; n <= i + 1; ++n) {
        for (int m = 1; m <= j + 1; ++m) {
            if (X[n - 1] == Y[m - 1]) {
                dp[n][m] = 1 + dp[n - 1][m - 1];//从对角线来
                path[n][m] = 1;
            }else {
                int len1 = dp[n - 1][m];//从上面来
                int len2 = dp[n][m - 1];//从左边来
                if (len1 >= len2) {
                    dp[n][m] = len1;
                    path[n][m] = 3;
                    
                }else {
                    dp[n][m] = len2;
                    path[n][m] = 2;    
                }
            }
        }
    }
    return dp[i + 1][j + 1];
}

//打印最长公共子序列
void backStrace(string str1, int n, int m) {
    if (n <= 0 || m <= 0) {//此处发生变化
        return;
    }
    if (path[n][m] == 1) {//表示对应元素是相等的
        backStrace(str1, n - 1, m - 1);//向对角线递归
        cout << str1[n-1];//此处发生变化
    }
    else {
        if (path[n][m] == 2) {
            backStrace(str1, n, m - 1);//向左递归
        }
        else {
            backStrace(str1, n - 1, m);//向上递归
        }
    }
}

int main() {
    int n = str1.size();
    int m = str2.size();
    cout << "动态规划算法非递归解法方案**********************************************************" << endl;
    dp.resize(n+1,vector<int>(m+1, 0));  //注意此处开辟时必须多加一个,代码14行和15行已经访问至i+1和j+1
    path.resize(n+1, vector<int>(m+1, 0));

    int size3 = LCS03(str1, n - 1, str2, m - 1);
    cout << "动态规划算法非递归结果输出: " << size3 << endl;   // hlword
    cout << "动态规划算法非递归次数输出: " << cnt3 << endl;

    cout << "打印DP数组" << endl;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cout << dp[i][j] << " ";
        }
        cout << endl;
    }
    cout << "打印path数组" << endl;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cout << path[i][j] << " ";
        }
        cout << endl;
    }
    cout << "打印最长子序列:";
    //backStrace(str1, n-1, m-1);
    backStrace(str1, n, m);//此处发生变化
    return 0;
}
