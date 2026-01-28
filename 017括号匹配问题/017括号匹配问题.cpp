// 017括号匹配问题
//
//给定一个只包括 '('，')'，'{'，'}'，'['，']' 的字符串 s ，判断字符串是否有效。
//有效字符串需满足：
//左括号必须用相同类型的右括号闭合。
//左括号必须以正确的顺序闭合。
//每个右括号都有一个对应的相同类型的左括号。

//解题思路
//对于每个字符，若是右括号，检查栈顶是否为对应的左括号，若匹配则弹出栈顶元素。
//若是左括号，将其压入栈中。
//最后检查栈是否为空，空则表示括号配对正确，非空则表示括号未完全匹配。

#include <iostream>
#include <string>
#include <map>
#include <unordered_map>
#include <stack>
using namespace std;

class Solution {
public:
    bool isValid(string s) {
        int n = s.size();
        if (n % 2 == 1) {
            return false;
        }
        unordered_map<char, char> pairs = { {')', '('},{']', '['},{'}', '{'} };
        stack<char> stk;
        for (char ch : s) {
            if (pairs.count(ch)) {//检查当前字符 ch 是否是一个右括号
                if (stk.empty() || stk.top() != pairs[ch]) {
                                  //栈空，但栈顶的元素不是对应的左括号，即栈顶的左括号和当前的右括号不匹配
                    return false;
                }
                stk.pop();        //匹配成功，弹出栈顶元素
            }
            else {
                stk.push(ch);     //若为左括号，则压栈
            }
        }
        return stk.empty();
    }
};

int main()
{
    std::cout << "Hello World!\n";
}

