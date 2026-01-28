//题目：
// 给定一个整数数组prices,其中prices[i]表示第i天的股票价格，设计一个算法来计算在最多完成一笔交易(即买卖一次股票)的情况下
// 能够获得的最大利润
//注意:
// 不能在买入股票前卖出股票 
//示例：
// 输入：[7,1,5,3,6,4] 
// 输出：5
// 解释：买入价格1，卖出价格6，最大利润6-1=5
//

#include <iostream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        if (prices.empty()) return 0;
        int result = 0;
        int minPrice = prices[0];
        for (int i = 1; i < prices.size(); ++i) {
            if (prices[i] > minPrice) {
                result = max(result, prices[i] - minPrice);
            }
            else {
                minPrice = prices[i];
            }
        }
        return result;
    }
};

class SolutionTest {
public:
    int maxProfit(vector<int>& prices) {
        if (prices.empty()) return 0;
        int result;
        int minPrices = prices[0];
        for (int i = 1; i < prices.size(); ++i) {
            if (prices[i] > minPrices) {
                result = max(result, prices[i] - minPrices);
            }
            else {
                minPrices = prices[i];
            }
        }
        return result;
    }
};

int main() {
    Solution solution;
    vector<int> prices = { 7,1,5,3,6,4 };
    int profit = solution.maxProfit(prices);
    cout << "Maximum profit:" << profit << endl;
}

