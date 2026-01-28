//题目
//  给定一个字符串s,找出其中不含有重复字符的最长子串的长度(滑动窗口问题)
//示例：
//    输入:s="abcabcbb"
//    输出:3 
//

#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

int lengthOfLongestSubstring(string s) {
    int max_length = 0;
    int left = 0;//左边界
    unordered_map<char, int> charIndex;//字符最后一次出现的索引
    for (int right = 0; right < s.length(); ++right) {
        if (charIndex.find(s[right]) != charIndex.end() && charIndex[s[right]] >= left) {
            left = charIndex[s[right]] + 1;
        }
        charIndex[s[right]] = right;
        max_length = max(max_length, right - left + 1);
    }
    return max_length;
}


int lengthOfLongestSubstringTest(string s) {
    int max_length = 0;
    int left = 0;
    unordered_map<char, int> charIndex;//字符最后一次出现的索引
    for (int right = 0; right <= s.length(); ++right) {
        if (charIndex.find(s[right]) != charIndex.end() && charIndex[s[right]] >= left) {
            left = charIndex[s[right]] + 1;
        }
        charIndex[s[right]] = right;
        max_length = max(max_length, right - left + 1);
    }
    return max_length;
}

int main() {
    string s1 = "abcabcbb";
    cout << "abcabcbb不重复子串的最大长度为:" << lengthOfLongestSubstring(s1) << endl;

    string s2 = "abba";
    cout << "abba不重复子串的最大长度为:" << lengthOfLongestSubstring(s2) << endl;

    return 0;
}

