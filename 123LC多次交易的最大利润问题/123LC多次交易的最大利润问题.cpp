//题目:
// 给定一个整数数组prices,其中prices[i]表示第i天的股票价格，设计一个算法来计算可以在多次交易(即买卖多次股票)的情况下
// 能够获得的最大利润。
//注意:
// 不能再买入股票前卖出股票 
//示例：
// 输入：[7,1,5,3,6,4] 
// 输出：7
// 解释：在第2天(股票价格=1)买入，在第3天(股票价格=5)卖出，利润为4，
//      然后在第4天(股票价格=3)买入，在第5天(股票价格=6)卖出，利润为3，
//      总利润为 4+3=7
//

#include <iostream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    //算法1:将一整天的多次交易收益计算出
    int maxProfit1(vector<int>& prices) {
        if (prices.empty()) return 0;
        int result = 0;
        for (size_t i = 1; i < prices.size(); ++i) {
            //建议将上述i修改为size_t,理由如下
            // 下方prices[i - 1]含有警告:C26451	算术溢出: 使用 4 字节值上的运算符 + ，然后将结果转换到 8 字节值。
            //i 的类型是 int（4 字节，有符号），而 prices.size() 的返回值是 size_t（无符号，通常 8 字节）
            //当 i 接近 int 的最大值（如 2147483647）时，i+1 会溢出为负数（如 -2147483648），
            // 与 size_t 比较时会隐式转换为一个极大的无符号数     
            //
            if (prices[i] > prices[i - 1]) {
                result += prices[i] - prices[i - 1];
            }
        }
        return result;
    }

    //算法2:根据数值的趋势图，寻找谷底和高峰(谷底买入，高峰卖出)
    int maxProfit2(vector<int>& prices) {
        if (prices.empty()) return 0;
        int result = 0;
        for (size_t i = 0; i < prices.size() - 1; ++i) {
            //i < prices.size() - 1,此处之所以-1，是因为对于末尾即便是谷底，但是后续不会在出现高峰，不买入
            //寻找谷底
            while (i < prices.size() - 1 && prices[i + 1] <= prices[i]) {
                ++i;
            }
            if (i == prices.size() - 1) break;
            int buyDay = i++;//买入时间，注意此处细节，等价于下方代码
            //int buyDay = i;
            //i++;

            //寻找顶点
            while (i< prices.size() - 1 && prices[i + 1]>prices[i]) {
                ++i;
            }
            int sellDay = i;
            result += prices[sellDay] - prices[buyDay];
        }
        return result;
    }
};

int main() {
    Solution solution;
    vector<vector<int>> test_cases = {
        {7,1,5,3,6,4},//测试用例1
        {1,2,3,4,5},  //测试用例2
        {7,6,4,3,1}   //测试用例3
    };
    for (auto& prices : test_cases) {
        cout << "Input: ";
        for (int price : prices) {
            cout << price << " ";
        }
        cout << endl;
        cout << "Output:" << solution.maxProfit1(prices) << endl;
    }
    cout << "****************************************" << endl;
    for (auto& prices : test_cases) {
        cout << "Input: ";
        for (int price : prices) {
            cout << price << " ";
        }
        cout << endl;
        cout << "Output:" << solution.maxProfit2(prices) << endl;
    }
}

