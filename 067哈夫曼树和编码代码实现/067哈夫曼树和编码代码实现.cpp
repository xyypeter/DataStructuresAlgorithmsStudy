#include <iostream>
#include <unordered_map>
#include <string>
#include <queue>
#include <functional>
using namespace std;

using uint = unsigned int;

class HuffmanTree
{
public:
	HuffmanTree()
		:minHeap_([](Node* n1, Node* n2)->bool {return n1->weight_ > n2->weight_; })
		, root_(nullptr)
	{}
	// 析构函数：释放所有节点资源
	~HuffmanTree() {
		clear(root_); // 递归释放所有节点
	}

	//创建哈夫曼树
	// 1.哈夫曼树的构建是一个贪心算法的过程，每次从所有节点中选择 权值最小的两个节点，
	// 2.合并为一个新节点，新节点的权值是这两个节点的权值之和。
	// 3.这个过程需要反复找到当前权值最小的节点，因此需要一个高效的数据结构来支持这一操作
	// 4.小根堆是一种完全二叉树，其特点是 堆顶元素是堆中的最小值
	void create(string str) {
		//先统计字符的权值
		unordered_map<char, uint> dataMap;
		for (char ch : str) {
			dataMap[ch]++;
		}
		//生成节点,放入小根堆中
		for (auto& pair : dataMap) {
			minHeap_.push(new Node(pair.first, pair.second));
		}
		while (minHeap_.size() > 1) {
			//获取两个权值最小的
			Node* n1 = minHeap_.top();
			minHeap_.pop();
			Node* n2 = minHeap_.top();
			minHeap_.pop();
			//生成父节点
			Node* node = new Node('\0', n1->weight_ + n2->weight_);
			node->left_ = n1;
			node->right_ = n2;
			minHeap_.push(node);
		}
		root_ = minHeap_.top();
		minHeap_.pop();
	}
	//哈夫曼编码
	string encode(string str) {
		getHuffmanCode();
		string encode_str;
		for (char ch : str) {
			encode_str.append(codeMap_[ch]);
		}
		return encode_str;
	}

	//哈夫曼解码
	string decode(string encode) {
		string decode_str;
		Node* cur = root_;
		for (char ch : encode) {
			if (ch == '0') {
				cur = cur->left_;
			}else {
				cur = cur->right_;
			}
			if (cur->left_ == nullptr && cur->right_ == nullptr){
				decode_str.push_back(cur->data_);//叶子节点上存储了字符数据
				cur = root_;
			}
		}
		return decode_str;
	}

private:
	struct Node {
		Node(char data, uint weight)
			: data_(data)
			, weight_(weight)
			, left_(nullptr)
			, right_(nullptr)
		{}
		char data_;   // 字符数据
		uint weight_; // 节点的权值
		Node* left_;  // 指向左孩子节点
		Node* right_; // 指向右孩子节点
	};
private:
	Node* root_;// 指向 Huffman 树的根节点
	unordered_map<char, string> codeMap_;//存储字符对应的哈夫曼编码
	using MinHeap = priority_queue<Node*, vector<Node*>, function<bool(Node*, Node*)>>;
	//优先队列（最小堆），用于构建 Huffman 树时，保证最小权重的节点优先出队
    //priority_queue 是 C++ STL 提供的 堆结构，但默认是最大堆
    //需要最小堆，所以 使用 function<bool(Node*, Node*)> 定义了比较规则
	MinHeap minHeap_;

private:
	//哈夫曼编码的输出接口
	void getHuffmanCode() {
		string code;
		getHuffmanCode(root_, code);
		for (auto& pair : codeMap_) {
			cout << pair.first << " : " << pair.second << endl;
		}
		cout << endl;
	}
	void getHuffmanCode(Node* root, string code) {
		if (root == nullptr) {
			return; // 递归终止条件
		}
		// 如果是叶子节点，存储编码
		if (root->left_ == nullptr && root->right_ == nullptr) {
			codeMap_[root->data_] = code;
			return;
		}
		// 前序遍历：根 -> 左 -> 右
		// 这里不需要显式访问根节点，因为根节点本身不需要编码
		getHuffmanCode(root->left_, code + "0");
		getHuffmanCode(root->right_, code + "1");
	}
	// 递归释放节点资源
	void clear(Node* root) {
		if (root == nullptr) {
			return;
		}
		// 递归释放左子树
		clear(root->left_);
		// 递归释放右子树
		clear(root->right_);
		// 释放当前节点
		delete root;
	}
};


int main()
{
	string str = "ABACDAEFDEGGAHGNNMBHJGUTUYHBBNBNBJHGSUYTUYTRFHGTHJ";
	HuffmanTree htree;
	htree.create(str);
	//htree.getHuffmanCode();//外部不需要字符的编码
	string encode = htree.encode(str);
	cout << "编码数据encode:" << encode << endl;
	cout << "解码数据decode:" << htree.decode(encode) << endl;
}

//额外补充:
//文件压缩和解压缩过程中出现的问题:
//    1.情况1,文件由20k->10K或者 由100MB变为20MB
//    2.情况2,文件由1K->经过压缩后变大(这是正常的)
// 
//文件的压缩和解压缩梳理:
//    1.读取文件的所有内容,按字节统计字节数据的权值,生成哈夫曼树
//    2.哈夫曼树->哈夫曼编码
//    3.编码(encode)将文件里面的内容按字节进行编码,编码后的内容按位存储,存储至磁盘文件中
//      但是需要注意的是,存储不仅存储0,1码,还要把原始文件字节数据以及权值(此处可能导致小文件压缩后变大)存储到压缩文件当中,才能生成哈夫曼树
//    4.有了哈夫曼树,才能继续读取压缩文件里面的0,1码,根据哈夫曼树解压缩,还原出原始的文件数据
// 
//

