#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <queue>
using namespace std;
using namespace std;

class TrieTree {
public:
	TrieTree() {
		root_ = new TrieNode('\0', 0);
	}

	//采用层次遍历的方式,释放资源
	~TrieTree() {
		queue<TrieNode*> que;//创建一个队列 que，用于存储待处理的节点
		que.push(root_);
		while (!que.empty()) {
			TrieNode* front = que.front();
			que.pop();
			for (auto& pair : front->nodeMap_) {
				//front->nodeMap_ 的作用是获取当前节点 front 的所有子节点，并将这些子节点放入队列中，以便后续释放它们的内存
				//假设字典树中有以下单词："apple" 和 "app"，字典树的结构如下：
				//          root
				//         /
				//	      a
				//	     /
				//	    p
				//	   /
				//	  p
				//	 /
				//	l
				//	|
				//	e
				//根节点 root_：
				//  nodeMap_ 中有一个键值对：{ 'a', 指向'a'的节点 }
				//节点 'a'：
				//  nodeMap_ 中有一个键值对：{ 'p', 指向'p'的节点 }
				//节点 'p'：
				//	nodeMap_ 中有一个键值对：{ 'p', 指向'p'的节点 }
				//...
				que.push(pair.second);
			}
			//总结释放的基本逻辑
			// 1.初始状态队列 que 包含 root_
			// 2.第一次循环取出root_,将root_的子节点放入队列，释放root_
			// 3.第二次循环取出队头节点,将其子节点加入队列，然后释放对头节点
			// ...
			// 直至字典树中的所有节点都被逐个释放，确保内存资源的正确回收
			//
			delete front;
		}
	}

	//添加单词串
	void add(const string& word) {
		TrieNode* cur = root_;
		for (int i = 0; i < word.size(); i++) {// O(m)
			auto childIt = cur->nodeMap_.find(word[i]);//节点的搜索
			if (childIt == cur->nodeMap_.end()) {
				//如果没有孩子节点,创建响应的节点,然后继续移动cur指向当前节点，遍历下一个字符,word[i]为存储字符,freqs_刚开始为0
				TrieNode* child = new TrieNode(word[i], 0);
				//将内容写入nodeMap中
				cur->nodeMap_.emplace(word[i], child);
				//cur指向孩子节点
				cur = child;
			}
			else {
				//如果相应节点已经存在,移动cur指针指向对应的字符节点
				cur = childIt->second;
			}
		}
		// cur指向了word单词的最后一个节点,所以需要++
		cur->freqs_++;
	}

	//void add(const string& word) {
	//    TrieNode* cur = root_;  
	//    for (char ch : word) {
	//        if (cur->nodeMap_.find(ch) == cur->nodeMap_.end()) {
	//            cur->nodeMap_[ch] = new TrieNode(ch, 0);
	//        }
	//        cur = cur->nodeMap_[ch];
	//        //如果 ch 不存在于 nodeMap_ 中，nodeMap_[ch] 会自动插入一个默认值（在这里是 nullptr），然后返回这个默认值
	//        //无论字符是否存在，cur 都需要移动到 nodeMap_[ch] 对应的节点,将 cur 的移动操作统一放在了 if 语句之后
	//    }
	//    cur->freqs_++;  
	//}

	//查询整个单词
	int query(const string& word) {
		//字典树查找的效率很高,时间复杂度为O(m),m表示要查找单词中包含字母的个数
		TrieNode* cur = root_;
		for (int i = 0; i < word.size(); i++) {
			auto childIt = cur->nodeMap_.find(word[i]);
			if (childIt == cur->nodeMap_.end()) {
				return 0;
			}
			cur = childIt->second;//将指针cur指向找到de字符
			//cur=childIt->second;的作用是从std::map<char,TrieNode*>中获取值(即TrieNode*指针),并将cur指向该节点
		}
		return cur->freqs_;
	}

	//前序递归遍历字典树(调用接口)
	void triePreorder() {
		string word;
		vector<string> wordList;
		triePreorder(root_, word, wordList);
		for (auto word : wordList) {
			cout << word << endl;
		}
		cout << endl;
	}

	//串的前缀搜索
	vector<string> queryPrefix(const string& prefix) {
		TrieNode* cur = root_;
		for (int i = 0; i < prefix.size(); i++) {
			auto childIt = cur->nodeMap_.find(prefix[i]);
			if (childIt == cur->nodeMap_.end()) {
				return {};
			}
			cur = childIt->second;
		}
		//cur指向了前缀的最后一个字符点
		vector<string> wordlist;
		triePreorder(cur, prefix.substr(0, prefix.size() - 1), wordlist);
		//上述至所以少传入一个字符,目的在于triePreorder
		//开始不是根节点会有添加字符的操作
		return wordlist;
	}

	//删除单词
	//删除略微复杂,因为利用字符串的公共前缀来减少查询时间,最大限度的减少无畏的字符串比较(公共前缀存在多份)
	void remove(const string& word) {
		TrieNode* cur = root_;
		TrieNode* del = root_;//表示从那个节点开始删除
		char delch = word[0]; //删除字符
		for (int i = 0; i < word.size(); i++) {
			auto childIt = cur->nodeMap_.find(word[i]);
			if (childIt == cur->nodeMap_.end()) {
				return;
			}
			//分析删除的情况
			//比如单词组为pool和po,删除po
			//情况1: 
			// 遍历至po的o时发现cur->freqs_ > 0,表示此处已经有一个单词,移动del指针(因为删除不能从p开始删除)
			//情况2:
			// 没有出现单个单词,但是出现共用字母cur->nodeMap_.size() > 1的情况(下方pre)
			//                      p
			//                      |
			//                      r
			//                      |
			//                      e
			//                     / \
			//                     p  v
			// 			           |  |
			// 			           a  i
			// 			           |  |
			// 			           r  e
			// 			           |  |
			// 			           e  w               
			//
			if (cur->freqs_ > 0 || cur->nodeMap_.size() > 1) {
				del = cur;
				delch = word[i];
			}
			//将cur移动至子节点
			cur = childIt->second;
		}

		if (cur->nodeMap_.empty()) {//此处遍历到单词的最后一个字符判断有无子节点
			//cur指向了末尾字符节点:word单词是存在的
			//                      p
			//                      |
            //                      r
            //                      |
            //                      e
            //                     / \
		    //                     p  v
		    // 			           |  |
		    // 			           a  i
		    // 			           |  |
		    // 			           r  e
		    // 			           |  |
		    // 			           e  w  
		    //
		    //左边prepare
		    //右边preview
		    //删除单词prepare需要删除pare这个几个字符
		    //
			TrieNode* child = del->nodeMap_[delch];
			del->nodeMap_.erase(delch);
			//释放相应的节点内存
			queue<TrieNode*> que;
			que.push(child);
			while (!que.empty()) {
				TrieNode* front = que.front();
				que.pop();
				//将当前节点的孩子节点全部加入队列
				for (auto& pair : front->nodeMap_) {
					que.push(pair.second);
				}
				//释放当前节点资源
				delete front;
			}
		}
		else {
			//                      p
            //                      |
            //                      r
            //                      |
            //                      e
            //                     / \
		    //                     p  v
			// 			           |  |
			// 			           a  i
			// 			           |  |
			// 			           r  e
			// 			           |  |
			// 			           e  w  
			//
			//假设上述pre也为一个单词,将会有如下情况:
			// 1.遍历到单词的最后一个字符 'e' 时，cur 指向 'e' 节点
			// 2.检查 cur->nodeMap_，发现 'e' 节点有子节点（'p' 和 'v'），即 cur->nodeMap_.empty() 为 false
			// 3.此时，不能删除 'e' 节点及其子树，因为 'e' 节点是 "prepare" 和 "preview" 的公共前缀
			// 4.只需要将 cur->freqs_ 置为 0，表示单词 "pre" 不再存在于字典树中
			cur->freqs_ = 0;
		}
	}
private:
	struct TrieNode {//节点类型定义
		TrieNode(char ch, int freqs) :ch_(ch), freqs_(freqs) {}
		char ch_;    //节点存储的字符数据
		int freqs_;  //单词的末尾字符存储单词的数量(频率--同样单词的个数)
		map<char, TrieNode*> nodeMap_;//存储孩子节点字符数据和节点指针的对应关系
		//std::map 中，first 和 second 是 std::pair 的两个成员，分别表示键（key）和值（value）
	};
private:
	void triePreorder(TrieNode* cur, string word, vector<string>& wordlist) {// 前序遍历 VLR
		if (cur != root_) {                  // V: 访问当前节点(如果不是根节点)
			word.push_back(cur->ch_);       // 将当前节点的字符添加到 word 中
			if (cur->freqs_ > 0) {           // 如果当前节点是一个单词的结尾,已经遍历到一个有效的单词
				wordlist.emplace_back(word);// 将 word 添加到 wordlist 中
			}
		}
		for (auto pair : cur->nodeMap_) {    // 递归处理所有孩子节点
			triePreorder(pair.second, word, wordlist);
		}
	}
	TrieNode* root_; //指向树的根节点
};

int main()
{
	TrieTree trie;
	trie.add("hello");//此处注意字典树的性质,每个结点的所有子节点包含的字符都不相同,第3个l和第4个l不在同一层
	trie.add("hello");
	trie.add("helloo");
	trie.add("hel");
	trie.add("hel");
	trie.add("hel");
	trie.add("china");
	trie.add("ch");
	trie.add("ch");
	trie.add("heword");
	trie.add("hellw");

	//   单词	路径	                频率
	//	hello	h->e->l->l->o	     2
	//	helloo	h->e->l->l->o->o	 1
	//	hel	    h->e->l	             3
	//	china	c->h->i->n->a	     1
	//	ch	    c->h	             2
	//	heword	h->e->w->o->r->d	 1
	//	hellw	h->e->l->l->w	     1

	cout << trie.query("hello") << endl;
	cout << trie.query("helloo") << endl;
	cout << trie.query("hel") << endl;
	cout << trie.query("china") << endl;
	cout << trie.query("ch") << endl;

	cout << "=====================" << endl;
	trie.triePreorder();
	cout << "=====================" << endl;
	vector<string> words = trie.queryPrefix("he");
	for (auto word : words) {
		cout << word << endl;
	}
	cout << endl;

	trie.remove("hellw");
	cout << "=====================" << endl;
	trie.triePreorder();
	return 0;
}
