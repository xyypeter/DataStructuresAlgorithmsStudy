//题目:
// 计算凭借字符串所需的最小步骤数,只能选用容器中的字符串作为拼接材料，可以重复使用
//例如:
// 输入:aabcca 6 aa bb cc a b c（使用材料aa bb cc a b c,将aabcca拼接出来，6表示容器当中的元素）
// 输出为:Minimum count:4 
// 
//原始材料:
// aa bb cc a b c   数量6
//dp[0]
// 表示拼接0个字符，需要几步，0步
//dp[1]
// 表示拼接1个字符a，最优解1
//dp[2]
// 表示拼接2个字符aa，可以是a+a,也可以是aa,但是a+a步骤为2，不如aa的步骤1，所以选择最优解1
//dp[3]
// 表示拼接3个字符aab，aab没有，从aa基础上增加最优解，为2
//dp[4]
// 表示拼接4个字符aabc，aab的最优解+c,3
//dp[5]
// 表示拼接5个字符aabcc，可以由aab+cc,此项最优解为3,或者aabc+c此项最优解为4，最终选择3
//dp[6]
// 表示拼接6个字符aabcca，可以由aabcc+a,最终最优解为4
//
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

//接收目标字符串和容器作为参数，并返回拼接目标字符串所需的最小次数
// 参数1:需要拼接的目标字符串 target
// 参数2:容器中的原始拼接材料 container
int minConcatenation(const string& target, const vector<string>& container) {
    vector<int> dp(target.length() + 1, INT_MAX);//target.length() + 1 此处+1是为了保证dp[0]的情况，后续从1开始
    dp[0] = 0;
    for (int i = 0; i <= target.length(); ++i) {
        for (const string& str : container) {
            if (i >= str.length() && dp[i - str.length()] != INT_MAX
                && target.substr(i - str.length(), str.length()) == str) {
                //1.i >= str.length()
                //  条件确保当前位置 i 之前有足够的空间来放置容器中的字符串str
                // 
                //2.dp[i - str.length()] != INT_MAX
                //  2.1 dp 数组用于记录到达目标字符串每个位置所需的最小拼接次数，初始值为 INT_MAX。
                //  2.2 这个条件表示如果要将str拼接到位置i,那么到达位置i-str.length()必须是可以到达的
                //  2.3 即 dp[i - str.length()] 不能是初始值 INT_MAX
                // 
                //3.target.substr(i - str.length(), str.length()) == str
                //  3.1 用于从目标字符串 target 中截取从位置 i - str.length() 开始，长度为 str.length() 的子字符串
                //      条件用于检查截取的子字符串是否与容器中的字符str相等
                //
                dp[i] = min(dp[i], dp[i - str.length()] + 1);
                //dp[i]表示当前值
                //dp[i - str.length()] + 1 表示如果将 str 拼接到位置 i，
                //  那么到达位置 i 所需的拼接次数等于到达位置 i - str.length() 的拼接次数加 1
            }
        }
    }
    return dp[target.length()] == INT_MAX ? -1 : dp[target.length()];
}

int minConcatenationtest(const string& target, const vector<string>& container) {
    vector<int> dp(target.length() + 1, INT_MAX);
    dp[0] = 0;
    for (int i = 0; i <= target.length(); ++i) {
        \
            for (const string& str : container) {
                if (i >= str.length() && dp[i - str.length()] != INT_MAX &&
                    target.substr(i - str.length(), str.length()) == str) {
                    dp[i] = min(dp[i], dp[i - str.length()] + 1);
                }
            }
    }
    return dp[target.length()] == INT_MAX ? -1 : dp[target.length()];
}

int main() {
    string target;
    cin >> target;
    int m;
    cin >> m;
    vector<string> container(m);
    for (int i = 0; i < m; i++) {//从标准输入容器中读取每个字符串
        cin >> container[i];
    }
    int result = minConcatenation(target, container);
    cout << "Minimum count:" << result << endl;
}
