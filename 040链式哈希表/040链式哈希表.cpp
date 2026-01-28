// 040链式哈希表
//
// 线性表探测哈希表的缺陷
// 1.发生哈希冲突时，时间复杂度会接近O(n)的时间复杂度，存储、查询等功能会变慢，是否可以优化？
// 2.多线程环境中，线性探测所用到的基于数组实现的哈希表，只能给全局的表用互斥锁来保证哈希表的原子操作，保证线程安全，没有并发量
//   但是在链式哈希表中，分段的锁，即保证了线程安全又有一定的并发量，提高了效率
// 
// 原始数字序列：12 18 21 24 33 45 67 72
// 
// (分段锁)0->21     
// (分段锁)1
// (分段锁)2->72
// (分段锁)3->24->45
// (分段锁)4->18->67
// (分段锁)5->12->33
// (分段锁)6
// (分段锁)7
// (分段锁)8
// (分段锁)9
// 
// 总结:哈希表大多的时间复杂度趋近于O(1),因为哈希冲突的存在
//      每个桶的链表比较长，链表搜索花费的时间就大，趋近于O(n)
//      所以散列结果越离散越好
// 优化一：当链表长度大于8,把每个桶中的链表转为红黑树
// 优化二：链式哈希表每个桶都可以创建自己的互斥锁，不同桶中的链表操作，可以并发执行起来
// 
//

#include <iostream>
#include <vector>
#include <list>
#include <algorithm>
using namespace std;

// 链式哈希表
class HashTable
{
public:
	HashTable(int size = primes_[0], double loadFactor = 0.75)
		: useBucketNum_(0)
		, loadFactor_(loadFactor)
		, primeIdx_(0)
	{
		if (size != primes_[0]) {
			for (; primeIdx_ < PRIME_SIZE; primeIdx_++) {//若哈希表的大小不是素数表首元素大小，遍历素数表，寻找大值
				if (primes_[primeIdx_] >= size)
					break;
			}
			if (primeIdx_ == PRIME_SIZE) {
				primeIdx_--;
			}
		}
		table_.resize(primes_[primeIdx_]);
	}
public:
	// 增加元素，不能重复插入key
	void insert(int key) {
	    // 判断扩容
		double factor = useBucketNum_ * 1.0 / table_.size();
		cout << "factor: " << factor << endl;
		if (factor > loadFactor_) {
			expand();
		}
		int idx = key % table_.size();
		if (table_[idx].empty()) {
			useBucketNum_++;
			table_[idx].emplace_front(key);//使用emplace_front函数将新元素插入链表前端
		}
		else {
			//使用全局::find泛型算法,而不是调用自己的成员方法find
			auto it = ::find(table_[idx].begin(), table_[idx].end(), key);
			if (it == table_[idx].end()) {
				//table_[idx].begin() 和 table_[idx].end() 分别表示桶（即链表）的开始和结束迭代器
				//find 函数的返回值是否是桶的末尾迭代器 table_[idx].end()，也就是元素 key 不在桶内
				//如果 key 不在当前桶中（即 it == table_[idx].end()），则将 key 插入到桶的链表头部
				table_[idx].emplace_front(key);
			}
		}
	}
	// 删除元素
	void erase(int key) {
		int idx = key % table_.size();// O(1)
		// 如果链表节点过长：如果散列结果比较集中（散列函数有问题！！！）
		//                 如果散列结果比较离散，链表长度一般不会过程，因为有装载因子
		auto it= ::find(table_[idx].begin(), table_[idx].end(), key);//O(n)
		if (it != table_[idx].end()) {
			table_[idx].erase(it);
			if (table_[idx].empty()) {
				useBucketNum_--;
			}
		}
	}

	//搜索元素
	bool find(int key) {
		int idx = key % table_.size();
		auto it = ::find(table_[idx].begin(), table_[idx].end(), key);
		return it != table_[idx].end();
	}

private:
	// 扩容函数
	void expand()
	{
		if (primeIdx_ + 1 == PRIME_SIZE){
			throw "hashtable can not expand anymore!";
		}
		primeIdx_++;      //素数下标++
		useBucketNum_ = 0;//桶个数置为0
		vector<list<int>>  oldTable;
		table_.swap(oldTable);
		//思考swap会不会效率很低？？？？
		//不会，swap本质上是交换了两个容器的成员变量
		//底层实现为，如果两个容器使用的空间配置器allocator是一样的，那么直接交换两个容器的成员变量即可，效率高
		//假如两个容器使用的空间配置器allocator是不一样的？
		// 上述情景意味着两个容器管理外部堆内存的方式不一样，则需要整个数据的交换，效率低
		//

		table_.resize(primes_[primeIdx_]);
		for (auto list : oldTable){
			for (auto key : list){
				int idx = key % table_.size();
				if (table_[idx].empty()){
					useBucketNum_++;
				}
				table_[idx].emplace_front(key);
			}
		}
	}

private:
	vector<list<int>> table_;         // 哈希表的数据结构
	int useBucketNum_;                // 记录桶的个数
	double loadFactor_;               // 记录哈希表装载因子
	static const int PRIME_SIZE = 10; // 素数表的大小
	static int primes_[PRIME_SIZE];   // 素数表
	int primeIdx_;                    // 当前使用的素数下标
};

int HashTable::primes_[PRIME_SIZE] = { 3, 7, 23, 47, 97, 251, 443, 911, 1471, 42773 };

int main()
{
	HashTable htable;
	htable.insert(21);
	htable.insert(32);
	htable.insert(14);
	htable.insert(15);
	htable.insert(22);
	htable.insert(67);
	cout << htable.find(67) << endl;
	htable.erase(67);
	cout << htable.find(67) << endl;
	return 0;
}


//哈希表(散列表)的总结
// 使关键字和其存储位置满足关系：存储位置=f(关键字)，这就是一种新存储技术-散列技术
// 散列技术是在记录的存储位置和它的关键此之间建立一个确定的关系f,使得每个关键字key对应一个存储位置f(key)
// 在查找时，根据这个确定的对应关系找到给定key的映射f(key),如果待查找集合中存在这个记录，则必定在f(key)的位置上
// 我们将上述的对应关系称之为散列函数(哈希函数)，采用散列技术将记录存储在一块连续的存储空间中，这块连续的存储空间
// 称为散列表或者哈希表
// 
// 优点：适用于快速的查找，时间复杂度O(1)
// 缺点：占用内存空间比较大，哈希表的空间效率还是不够高
// 
// 散列函数设计特点：
//                1.计算简单
//                2.散列地址分布均匀
//                3.一般采用除留余数法f(key)=key mod p,不仅可以对关键字直接取模，也可以折叠、平方取中法等运算之后取模
//                  p的取值很重要，一般取素数，否则冲突的概率会比较大
// 
// 散列冲突的处理办法：
//                  1.线性探测
//                  2.链地址法
// 
// 
//

