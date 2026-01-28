// 041哈希应用大数据查重一

#include <iostream>
#include <vector>
#include <unordered_set> //用于存储不重复的元素集合，主要关注元素的存在与否
#include <unordered_map> //用于存储键值对，主要关注通过键快速查找对应的值
#include <stdlib.h>
#include <time.h>
#include <string>
using namespace std;


//特点	             unordered_set	                   unordered_map
//数据类型	存储单一的元素（每个元素是一个值）	存储键值对（每个元素是一个键和值的组合）
//是否允许重复	不允许重复元素	                        不允许重复键（值可以重复）
//查找方式	    查找元素是否存在	                        查找特定键的值
//访问元素	    只能访问元素本身	                        通过键访问对应的值
//常用操作	
//              insert,                                   insert,
//              find,(与后方一致)                  find,(查找指定键，若找到则返回对应的键值对，否则返回 end())
//              erase,                                     erase, 
//        count(检查元素是否存在，返回0或者1)               operator[]（通过键访问值，若键不存在，会插入一个默认值）

int main()
{
	// 模拟问题1，vector中放原始的数据
	vector<int> vec;
	srand(time(NULL));
	for (int i = 0; i < 10000; i++) {
		vec.push_back(rand() % 10000);
	}
	unordered_set<int> s1;
	for (auto key : vec) {
		auto it = s1.find(key);
		if (it == s1.end()) {
			s1.insert(key);
		}
		else {
			cout << "key:" << key << endl;
			break;
		}
	}
	// 模拟问题2，统计重复数字以及出现的次数
	unordered_map<int, int> m1;
	for (int key : vec) {
		auto it = m1.find(key); // O(1)
		if (it == m1.end()){
			m1.emplace(key, 1);  // O(1)
		}
		else{
			it->second += 1;
		}
		//上述代码等价于	m1[key]++;,原理分析如下
		// 首先，查找 key 是否存在于 m1 中
		// 如果 key 不存在，则插入一个键值对：key -> 0（int 类型的默认值），然后返回这个位置
		// 如果 key 存在，则返回该位置并增加该位置对应的值（即 ++ 操作）
		// 
	}

	for (auto pair : m1) {//打印重复的数字以及个数
		if (pair.second > 1) {
		    cout<<"key: "<<pair.first<<"cnt:" << pair.second << endl;
		}
	}

	//模拟问题3，一组数据有重复，将重复的数字过滤掉，每个数字只出现一次
	//unordered_multiset 适用于不关心元素顺序但需要存储多个相同元素的场景
	unordered_set<int> s2;//不允许重复元素
	for (auto key : vec) {
		//insert：如果你想插入一个元素，你首先需要创建一个临时元素，然后通过 insert 插入该元素。
		//emplace：允许你直接在容器中就地构造元素，而无需显式地创建一个临时对象。
		s2.emplace(key);
	}

}
