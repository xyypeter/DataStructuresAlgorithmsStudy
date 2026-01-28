// 019中缀表达式转后缀表达式
#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <unordered_map>
#include <cctype>
#include <cstdlib>
using namespace std;

//目的：
// (1+2)*(3+4)===>12+34+*
// 2+(4+6)/2+6/3===>2 4 6 + 2 /+ 6 3 /+
//1.中缀表达式=》逆波兰表达式(后缀表达式)
//2.栈计算逆波兰表达式(使用018的理论然后计算)
class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        stack<int> stk;
        int n = tokens.size();
        for (int i = 0; i < n; i++) {
            string& token = tokens[i];
            if (isNumber(token)) {
                stk.push(atoi(token.c_str()));  // 将数字压栈
            }
            else {
                int num2 = stk.top(); stk.pop();
                int num1 = stk.top(); stk.pop();
                switch (token[0]) {
                case '+':
                    stk.push(num1 + num2);
                    break;
                case '-':
                    stk.push(num1 - num2);
                    break;
                case '*':
                    stk.push(num1 * num2);
                    break;
                case '/':
                    stk.push(num1 / num2);
                    break;
                }
            }
        }
        return stk.top();  // 返回最终计算结果
    }
    //判断是否为数字
    bool isNumber(const string& token) {
        return !(token == "+" || token == "-" || token == "*" || token == "/");
    }
    //中缀转后缀
    vector<string> infixToPostfix(const string& infix) {
        vector<string> postfix;                     // 创建后缀表达式变量
        stack<char> ops;                            // 存储运算符
        int n = infix.size();
        unordered_map<char, int> precedence = {{'+', 1}, {'-', 1}, {'*', 2}, {'/', 2}};// 运算符优先级

        for (int i = 0; i < n; i++) {
            char ch = infix[i];
            // 如果是数字
            if (isdigit(ch)) {
                string num = "";
                while (i < n && isdigit(infix[i])) {
                    num += infix[i];
                    i++;
                }
                i--;                     // 回退一步，确保外层循环不会跳过该字符
                postfix.push_back(num);  // 将数字添加到后缀表达式
            }
            // 如果是左括号
            else if (ch == '(') {
                ops.push(ch);
            }
            // 如果是右括号
            else if (ch == ')') {
                while (!ops.empty() && ops.top() != '(') {
                    postfix.push_back(string(1, ops.top()));  // 弹出并加入后缀表达式
                    ops.pop();
                }
                ops.pop();  // 弹出 '('
            }
            // 如果是运算符
            else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
                while (!ops.empty() && precedence[ops.top()] >= precedence[ch]) {
                    //!ops.empty()检查栈是否为空,如果栈为空,说明没有运算符可以弹出，循环终止
                    //precedence[ops.top()] >= precedence[ch]检查栈顶运算符的优先级是否大于或等于当前运算符（ch）的优先级
                    //如果是则意味着 当前运算符需要等到更高优先级的运算符被处理后才能处理
                    //否则压栈
                    postfix.push_back(string(1, ops.top()));  // 弹出并加入后缀表达式
                    ops.pop();
                }
                ops.push(ch);  // 将当前运算符压栈
            }
        }

        // 弹出所有运算符
        while (!ops.empty()) {
            postfix.push_back(string(1, ops.top()));
            ops.pop();
        }
        cout << "后缀表达式为：";
        for (const string& s : postfix) {
            cout << s ;
        }
        cout << endl;
        return postfix;
    }
};

int main() {
    string infix = "2+(4+6)/2+6/3";
    cout << "前缀表达式为：" << infix << endl;
    Solution sol;
    vector<string> postfix = sol.infixToPostfix(infix);
    int result = sol.evalRPN(postfix);
    cout << "运算结果为：" << result << endl;
}
