//097动态规划算法斐波那契问题
//1.定义 
//   递推关系表示为    
//                    /0             当n=0
//               F(n)= 1             当n=1
//                    \F(n-1)+F(n-2) 当n>=2
//   前几项:0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55, 89, 144, …
// 
//2.特点
//  2.1 递归性质：每一项都是前两项之和。
//  2.2 增长速度:近似指数增长
// 
//3.示例
//                            func1(5)   参数：指定个数的斐波那契数列     分解至最开始的前两个数字了  1  1
//                  func1(4)                   func1(3)
//            func1(3)   func1(2)          func1(2)  func1(1)
// 
//
#include <iostream>
#include <algorithm>
using namespace std;

//分治递归求解上述问题
int fabnacci1(int n) {
	if (n == 1 || n == 2) {
		return 1;
	}
	else {
		return fabnacci1(n - 1) + fabnacci1(n - 2);
	}
}

//由于分治算法导致子问题被重复求解，所以考虑使用动态规划
int fabnacci2(int n, int dp[]) {
	if (dp[n] > 0) { // 子问题n之前被求解过了
		return dp[n];
	}
	if (n == 1 || n == 2) {
		dp[n] = 1;
		return 1;
	}else {
		dp[n] = fabnacci2(n - 1, dp) + fabnacci2(n - 2, dp);
		return dp[n] ;
	}
}

int main()
{
	cout << "分治算法算法递归求解 ";
	int n1 = 10;
	int val1 = fabnacci1(n1);
	cout << val1 << endl;

	//                            func1(5)   参数：指定个数的斐波那契数列     分解至最开始的前两个数字了  1  1
    //                  func1(4)                   func1(3)
    //            func1(3)   func1(2)          func1(2)  func1(1)
    //怎么描述子问题最优解的性质 = 》 问题的状态 = 》dp[i]:斐波那契数列中第i个数字的值
	cout << "动态规划算法递归求解 ";
	int n2 = 10;    
	int *dp = new int[static_cast<size_t>(n2) + 1]();
	int val2 = fabnacci2(n2, dp);
	cout << val2 << endl;

	//状态： dp[i] 斐波那契数列中第i个数字的值
	//	状态的转移方程了 :
	//dp[1] = 1
	//dp[2] = 1
	//dp[3] = dp[3 - 1] + dp[3 - 2] = dp[2] + dp[1] = 2
	//dp[i] = dp[i - 1] + dp[i - 2]  条件：i > 2
	cout << "动态规划算法非递归求解 ";
	const int n3 = 10;
	int dp3[n3 + 1] = { 0 };
	dp3[1] = dp3[2] = 1;
	for (int i = 3; i <= n3; ++i) {
		dp3[i] = dp3[i - 1] + dp3[i - 2];
	}
	cout << dp3[n3] << endl;

    return 0;
}

