//题目:（滑动窗口）
// 给定一个字符串s、一个字符串t,返回s中涵盖t所有字符的最小子串，如果s中不存在涵盖t所有字符串，则返回空字符串""
//注意:
// 对于t中重复字符，寻找的子字符串中该字符数量必须不少于t中该字符数量 
//示例1:
// 输入：s="ADOBECODEBANC" t="ABC"
// 输出: "BANC"（虽然子串中的ADOBEC也含有ABC,但是不如BANC短，所以选择BANC）
// 解释: 最小覆盖子串"BANC"包含来自字符串t的'A'  'B' 'C'
//
//示例运行
//输入：s = "ADOBECODEBANC", t = "ABC"
//
//步骤：
//need = { 'A':1, 'B' : 1, 'C' : 1 }。
//
//滑动窗口逐步扩展和收缩：
//窗口 "ADOBEC" 包含 A, B, C，记录长度 6。
//
//窗口 "CODEBA" 包含 A, B, C，记录长度 6。
//
//窗口 "BANC" 包含 A, B, C，记录长度 4（最小）。
//
//输出："BANC"。

#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

string minWindow(string s, string t) {
    if (s.find(t) != string::npos) return t;
    unordered_map<char, int> need, window;
    for (char c : t) need[c]++;  // 统计 t 的字符频率({'A':1, 'B':1, 'C':1})
    int left = 0, right = 0;
    int valid = 0;  // 当前窗口中满足 need 条件的字符数量
    int start = 0, minLen = INT_MAX;
    while (right < s.size()) {
        char c = s[right];
        right++;
        if (need.count(c)) {
            window[c]++;
            if (window[c] == need[c]) {
                valid++;  // 当下字符的数量已满足要求
            }
        }
        //步骤 1: right = 0 → 'A'
        //1.c = 'A'（s[0]）
        //2.right++ → right = 1
        //3.need.count('A') 为 true：
        //   3.1 window['A']++→{ 'A':1 }
        //   3.2 window['A'] == need['A']（1 == 1），valid++ → valid = 1
        //....................................


        //当窗口满足条件时，尝试收缩left(左移)
        while (valid == need.size()) {
            //更新最小窗口
            //当前窗口[0, 6) → "ADOBEC"，长度 6
            //right - left = 6 < minLen（INT_MAX）：
            //    更新 start = 0, minLen = 6
            if (right - left < minLen) {
                start = left;
                minLen = right - left;
            }

            //步骤 2: left = 0 → 'A'
            //d = 'A'（s[0]）
            //left++ → left = 1
            //need.count('A') 为 true：
            //    window['A'] == need['A']（1 == 1），valid-- → valid = 2。
            //    window['A']--→{ 'A':0, 'B' : 1, 'C' : 1 }。
            //此时 valid != need.size()，退出内层循环
            char d = s[left];
            left++;
            if (need.count(d)) {  // 如果移出的字符是 t 中的字符
                if (window[d] == need[d]) {
                    valid--;      // 该字符不再满足要求
                }
                window[d]--;
            }
        }
    }
    return minLen == INT_MAX ? "" : s.substr(start, minLen);
    //调用 s.substr(resultStart, resultLen) 提取子串,从开始位置，提取resultLen长度
}

int main() {
    string s1 = "ADOBECODEBANC", t1 = "ABC";
    cout << minWindow(s1, t1) << endl;
}

