//动态规划算法,三角函数求和
//1.问题描述
// 给定一个三角形，找出自定向下的最小路径和，每一步智能移动到下一行中相邻的节点上:
// 例如: 给定三角形
//             [2]
//            [3,4]
//           [6,5,7]
//          [4,1,8,3]
// 自顶向下的最小路径之和为11(即，2+3+5+1=11)
// 
// 说明:如果你可以只是用O(n)的额外空间(N为三角行的总行数)来解决这个问题
//
// 
//方法1 
//#include <iostream>
//#include <algorithm>
//#include <string>
//#include <vector>
//using namespace std;
//
//
//int main(){
//	vector<int> v1 = { 2 };
//	vector<int> v2 = { 3,4 };
//	vector<int> v3 = { 6,5,7 };
//	vector<int> v4 = { 4,1,8,3 };
//	vector<vector<int>> v = { v1,v2,v3,v4 };
//
//	// 状态：dp[i][j] : 第i行j列元素开始选择数字，的和的最大值
//	int** dp = nullptr;
//	dp = new int* [v.size()];
//	for (int i = 0; i < v.size(); ++i) {
//		dp[i] = new int[v4.size()]();
//	}
//
//	int n = v.size() - 1;
//	for (int i = 0; i < v4.size(); ++i) {
//		dp[n][i] = v[n][i];
//	}
//
//	for (int i = n - 1; i >= 0; --i) {
//		for (int j = 0; j < v[i].size(); ++j) {
//			dp[i][j] = std::min(dp[i + 1][j], dp[i + 1][j + 1]) + v[i][j];
//		}
//	}
//
//	cout << dp[0][0] << endl;
//
//	// 释放dp数组的内存
//	for (int i = 0; i < v.size(); ++i) {
//		delete[]dp[i];
//	}
//	delete[]dp;
//	return 0;
//}

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int minimumTotal(vector<vector<int>>& triangle) {
    if (triangle.empty()) return 0;
    // triangle.size() - 2 从倒数第二行开始向上计算
    for (int row = triangle.size() - 2; row >= 0; --row) {
        for (int col = 0; col < triangle[row].size(); ++col) {
            // 当前值加上下一行相邻两个中的较小值
            triangle[row][col] += min(triangle[row + 1][col], triangle[row + 1][col + 1]);
        }
    }
    return triangle[0][0];
}


//计算过程分析:
//        [2]
//       [3, 4]
//     [6, 5, 7]
//    [4, 1, 8, 3]
//1.从倒数第二行开始：
//  第3行：6 + min(4, 1) = 7
//  第3行：5 + min(1, 8) = 6
//  第3行：7 + min(8, 3) = 10
//  更新后：
//      [2]
//      [3, 4]
//      [7, 6, 10]
//      [4, 1, 8, 3]
//2.处理第2行：
//  3 + min(7, 6) = 9
//  4 + min(6, 10) = 10
//  更新后：
//      [2]
//      [9, 10]
//      [7, 6, 10]
//      [4, 1, 8, 3]
//3.处理第1行：
//  2 + min(9,10) = 11
//

int main() {
    vector<vector<int>> triangle = {
        {2},
        {3,4},
        {6,5,7},
        {4,1,8,3}
    };
    cout << "Minimum path sum: " << minimumTotal(triangle) << endl;
    return 0;
}