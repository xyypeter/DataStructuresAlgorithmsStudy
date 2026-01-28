// 043找出第一个没有重复出现的字符
#include <iostream>
#include <vector>
#include <unordered_set> //用于存储不重复的元素集合，主要关注元素的存在与否
#include <unordered_map> //用于存储键值对，主要关注通过键快速查找对应的值
#include <stdlib.h>
#include <time.h>
#include <string>
using namespace std;


int main()
{
    string src= "jjhfgiyuhrtytrs";
    unordered_map<int, int> m;
    for (char ch : src) {
		auto it = m.find(ch); // O(1)
		if (it == m.end()) {
			m.emplace(ch, 1);  // O(1)
		}
		else {
			it->second += 1;
		}
        //m[ch]++;
    }

	for (char ch : src) {
		if (m[ch] == 1) {
			cout << "第一个没有重复出现过的字符是:" << ch << endl;
			return 0;
		}
	}
	cout << "所有字符都重复出现过！" << endl;
	return 0;
}


//大数据查重，哈希表解决办法总结，查重或者统计的次数，查询的效率高但是占用内存空间较大
//题目中没有对内存的使用提出限制，优先使用哈希表
