// 018逆波兰表达式求值

//逆波兰表达式：
//逆波兰表达式是一种后缀表达式，所谓后缀就是指算符写在后面
//
//平常使用的算式则是一种中缀表达式，如(1 + 2)* (3 + 4) 
//该算式的逆波兰表达式写法为((1 2 + ) (3 4 + )*) 
//
//逆波兰表达式主要有以下两个优点：
//
//去掉括号后表达式无歧义，上式即便写成 1 2 + 3 4 + *也可以依据次序计算出正确结果。
//适合用栈操作运算：遇到数字则入栈；遇到算符则取出栈顶两个数字进行计算，并将结果压入栈中

//操作步骤：
//1.遇到数字直接入栈
//2.遇到符号，出栈两个数字 
//3.运算两个数字，把结果在入栈


#include <iostream>
#include <string>
#include <map>
#include <unordered_map>
#include <stack>
#include <vector>
using namespace std;

class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        stack<int> stk;
        int n = tokens.size();
        for (int i = 0; i < n; i++) {
            string& token = tokens[i];
            if (isNumber(token)) {
                stk.push(atoi(token.c_str()));//发现是数字，将数字压栈，atoi将字符串转为int类型
            }
            else {
                int num2 = stk.top();
                stk.pop();
                int num1 = stk.top();
                stk.pop();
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
        return stk.top();//返回最终计算结果
    }
    bool isNumber(string& token) {
        return !(token == "+" || token == "-" || token == "*" || token == "/");
    }
};

int main()
{
    std::cout << "Hello World!\n";
}

