#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <list>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

#undef UNICODE
#include <Windows.h>

// 倒排项
struct InvertTerm
{
	InvertTerm(string docid, int freqs, int location)
		: docid_(docid)
		, freqs_(freqs){
		locations_.emplace_back(location);
	}
	bool operator==(const InvertTerm& term) const{
		return docid_ == term.docid_;
	}
	bool operator<(const InvertTerm& term) const{
		return docid_ < term.docid_;
	}
	string docid_;        // 单词所在的文档
	int freqs_;           // 单词出现的次数
	list<int> locations_; // 单词出现的位置
};

// 倒排列表
class InvertList{
public:
	// 添加倒排项
	void addTerm(string docid, int location){
		for (auto& term : termList_){
			if (term.docid_ == docid){// 表示docid已经创建了
				term.freqs_++;
				term.locations_.emplace_back(location);//将单词出现的位置再次添加
				return;
			}
		}
		// 第一次创建docid文档的倒排项
		termList_.emplace_back(docid, 1, location);
		//特性	               push_back	                  emplace_back
		//参数	          接受一个已经构造好的对象	             接受构造对象所需的参数列表
		//构造方式	      先构造对象，再拷贝或移动到容器	     直接在容器中构造对象
		//性能	          可能涉及拷贝或移动操作，性能较低	     避免拷贝或移动操作，性能更高
		//适用场景	      适合已经存在的对象	                 适合直接构造新对象
	}
	// 获取倒排列表内容
	const list<InvertTerm>& getInvertList() const{
		return termList_;
	}
private:
	list<InvertTerm> termList_;  // 存储当前倒排列表所有的倒排项
};

// 倒排索引
class InvertIndex{
public:
	// 设置文档搜索的根路径
	void setSearchPath(string path){
		cout << "搜索文件...";
		getAllFile(path.c_str());
		cout << "完成!" << endl;
		cout << "开始创建倒排索引";
		createInvertIndex();
		cout << "完成!" << endl;
	}

	// 查询接口
	void query(string phrase){
		// 先进行句子分词操作
		vector<string> wordList;
		//按照空格进行分词
		char* word = strtok(const_cast<char*>(phrase.c_str()), " ");
		while (word != nullptr){
			// 去除单词前后的空白字符（如空格、制表符、换行符等）
			word = trim(word);
			if (strlen(word) > 0){
				// 如果单词长度大于0，将其添加到分词列表中
				wordList.emplace_back(word);
			}
			// 继续分词
			word = strtok(nullptr, " ");
		}
		if (wordList.empty())
			return;
		// 如果分词列表中只有一个单词
		if (wordList.size() == 1){
			// 在倒排索引中查找该单词
			auto it = invertMap_.find(wordList[0]);
			if (it == invertMap_.end()){
				cout << "未搜索到任何匹配的内容!" << endl;
				return;
			}
			for (auto& term : it->second.getInvertList()){
				// 如果找到该单词，遍历其倒排列表并输出结果
				cout << term.docid_ << " freqs:" << term.freqs_ << endl;
			}
		}else{
			// 如果分词列表中有多个单词，需要对这些单词的搜索结果进行合并处理
			vector<InvertList> invertList;//此处注意不能开始初始化大小，因为查找的内容可能不存在
			for (int i = 0; i < wordList.size(); i++){
				auto it = invertMap_.find(wordList[i]);
				// 如果找到该单词的倒排列表，将其添加到 invertList 中
				if (it != invertMap_.end()){//暂时只考虑在的情况
					invertList.emplace_back(it->second);
				}
			}
			// 开始遍历所有的倒排列表，求里面倒排项的交集
			vector<InvertTerm> termShared;// 创建termShared,用于存储交集的倒排项
			// 初始化 v1 为第一个倒排列表
			vector<InvertTerm> v1(invertList[0].getInvertList().begin(),invertList[0].getInvertList().end());
			for (int i = 1; i < invertList.size(); i++){
				// 从第二个倒排列表开始，依次与 v1 求交集
				vector<InvertTerm> v2(invertList[i].getInvertList().begin(),invertList[i].getInvertList().end());
				// 对 v1 和 v2 进行排序，set_intersection 要求输入是有序的
				sort(v1.begin(), v1.end());
				sort(v2.begin(), v2.end());
				// 使用 set_intersection 求 v1 和 v2 的交集，结果存储在 termShared 中
				// 一定注意使用set_intersection求交集,一定保证V1和V2是有序的
				set_intersection(v1.begin(), v1.end(),v2.begin(), v2.end(),back_inserter(termShared));
				// 将交集结果 termShared 赋值给 v1，继续与下一个倒排列表求交集
				v1.swap(termShared);
				// 清空 termShared，准备存储下一次的交集结果
				termShared.clear();
			}
			// 得分排名比较高的倒排项
			for (auto& term : v1){
				cout << term.docid_ << " freqs:" << term.freqs_ << endl;
				cout << "locations:";
			}
		}
	}
	// 设置文档搜索的后缀名过滤
	void setSuffix(string suffix){
		suffix_ = suffix;
	}
private:
	// 去掉分词后  单词前后多余的字符 \t\t\tsdfads\t\n
	char* trim(char* word) {
		int i = 0;
		while (word[i] != '\0') {
			if (word[i] == ' ' || word[i] == '\t' || word[i] == '\n') {
				i++;
			}else {
				break;
			}
		}
		int j = i;
		while (word[j] != '\0') {
			if (word[j] == ' ' || word[j] == '\t' || word[j] == '\n') {
				break;
			}
			j++;
		}
		word[j] = '\0';
		return word + i;
	}

	//创建倒排索引结构
	void createInvertIndex() {
		for (string& filePath : fileList_) {
			cout << ".";
			FILE* pf = fopen(filePath.c_str(), "r");
			if (pf == nullptr) {
				cerr << filePath << ".......打开失败!" << endl;
				continue;
			}
			//按行读取文件里面的内容,按照" "空格进行分词
			vector<string> wordList;     //储从文件中读取的单词列表
			int location = 0;            //单词在文件中的位置偏移量
			const int LINE_SIZE = 2048;  //定义常量表示每行文本的最大长度
			char line[LINE_SIZE] = { 0 };//用于存储从文件中读取的一行文本
			while (!feof(pf)) {
				//读一行文件内容
				fgets(line, LINE_SIZE, pf);
				//按空格" "进行分词
				char* word = strtok(line, " ");
				while (word != nullptr) {
					word = trim(word);
					if (strlen(word) > 0) {
						wordList.emplace_back(word);
					}
					word = strtok(nullptr, " ");
				}
			    //开始给wordList里面的单词创建或者修改倒排列表
				for (string& w : wordList) {
					location++;
					auto it = invertMap_.find(w);
					if (it == invertMap_.end()) {
					    //如果单词 w 不在 invertMap_ 中，表示这是第一次遇到该单词
						//调用 InvertList 的 addTerm 方法，将当前文件路径 filePath 和单词位置 location 添加到倒排列表中
						InvertList list;
						list.addTerm(filePath, location);
						invertMap_.emplace(w, list);
					}else {
						it->second.addTerm(filePath, location);
					}
				}
			}
			fclose(pf);
		}
	}
	//strtok工作原理
	//第一次调用： 
	// 1.1strtok 会从 str 中查找第一个不包含在 delimiters 中的字符，作为子字符串的起始位置
	// 1.2然后继续查找，直到遇到 delimiters 中的任意一个字符，将其替换为 \0（字符串结束符），并返回当前子字符串的指针
	//第二次调用:
	// 2.1传入 nullptr，strtok 会从上一次分割的位置继续查找下一个子字符串
	// 2.2重复上述过程，直到整个字符串被分割完毕
	//
	//创建倒排索引结构,假设有以下输入：
	//wordList = { "apple", "banana", "apple" }。
	//filePath = "file1.txt"。
	//location 初始值为 0。
	//执行过程：
	//处理 "apple"：
	//  location = 1。
	//	invertMap_ 中没有 "apple"，新建倒排列表并添加("file1.txt", 1)
	//处理 "banana"：
	//	location = 2。
	//	invertMap_ 中没有 "banana"，新建倒排列表并添加("file1.txt", 2)
	//处理 "apple"：
	//	location = 3。
	//	invertMap_ 中已有 "apple"，更新倒排列表并添加("file1.txt", 3)
	//最终的invertMap_为
	//{
    //	"apple": [("file1.txt", 1), ("file1.txt", 3)] ,
    //	"banana" : [("file1.txt", 2)]
    //}
	
	// 递归扫描路径下面所有的文件
	int getAllFile(const char* Path){
		//szFind：用于存储查找路径的缓冲区
		char szFind[MAX_PATH];
		//FindFileData：WIN32_FIND_DATA 结构体，用于存储找到的文件或目录的信息
		WIN32_FIND_DATA FindFileData;
		//strcpy 和 strcat：将 Path 和 "\\*.*" 拼接成完整的查找路径（例如 C:\\path\\*.*），表示查找该路径下的所有文件
		strcpy(szFind, Path);
		strcat(szFind, "\\*.*");
		//FindFirstFile：开始查找文件，返回一个句柄 hFind
		HANDLE hFind = FindFirstFile(szFind, &FindFileData);
		if (INVALID_HANDLE_VALUE == hFind)
			return -1;
		do{
			//检查当前项是否为目录
			if (FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY){
				//如果是目录则跳过当前目录（.）和上级目录（..）
				if (strcmp(FindFileData.cFileName, ".") != 0 && strcmp(FindFileData.cFileName, "..") != 0){
					//构造子目录的完整路径
					char szFile[MAX_PATH] = { 0 };
					strcpy(szFile, Path);
					strcat(szFile, "\\");
					strcat(szFile, FindFileData.cFileName);
					//递归调用
					getAllFile(szFile);
				}
			}else{
				//提取文件名（FindFileData.cFileName)
				string fileName(FindFileData.cFileName);
				//检查文件名是否以 suffix_ 结尾
				int pos = fileName.find(suffix_);  // abcd.cpp   pos:4 +4(.cpp) 
				//如果符合条件，构造文件的完整路径（例如 C:\\path\\file.cpp），并将其添加到 fileList_ 中
				if (pos != string::npos && pos + suffix_.size() == fileName.size()){
					std::cout << Path << "\\" << FindFileData.cFileName << std::endl;
					string filePath(Path);
					filePath.append("\\");
					filePath.append(fileName);
					fileList_.emplace_back(filePath);
				}
			}
		} while (FindNextFile(hFind, &FindFileData));
		//关闭查找句柄
		FindClose(hFind);
		return 0;
	}
private:
	string suffix_;          // 过滤文档后缀   .cpp .cc .cxx .c
	list<string> fileList_;  // 存储所有需要建立倒排的文件
	unordered_map<string, InvertList> invertMap_; // 词典+倒排列表 （键为单词,值为倒排列表）
};

int main()
{
	InvertIndex index;
	index.setSuffix(".cpp");
	index.setSearchPath("E:\\CppVs2019Code\\C++DataStructuresAlgorithms");//遍历指定路径下的所有文件
	for (;;){
		char buf[128] = { 0 };
		cout << "搜索内容:";
		cin.getline(buf, 128);
		index.query(buf);  // grep
	}
	cout << endl;
}

//本地搜索引擎流程模拟
/*
假设E:\CppVs2019Code\C++DataStructuresAlgorithms\路径下有两个Cpp文件
   - file1.cpp
   - file2.cpp
file1.cpp内容如下:
int main() {
	int a = 10;
	int b = 20;
	return a + b;
}

file1.cpp内容如下:
void print(int value) {
	std::cout << value << std::endl;
}
搜索引擎工作流程
1.初始化
  1.1调用 index.setSuffix(".cpp") 设置文件后缀过滤
  1.2调用 index.setSearchPath("E:\\CppVs2019Code\\C++DataStructuresAlgorithms") 扫描目录并构建倒排索引

2.倒排索引构建
  2.1 对 file1.cpp 分词
分词结果如下
1.  int
2.  main()
3.  {
4.  int
5.  a
6.  =
7.  10;
8.  int
9.  b
10. =
11. 20;
12. return
13. a
14. +
15. b;
16. }
      2.1.1 单词 int 出现在位置 1、3、8
	  2.1.2 单词 main 出现在位置 2
	  2.1.3 单词 return 出现在位置 12

  2.2 对 file2.cpp 分词
      2.2.1 单词 void 出现在位置 1(假设的数字)
	  2.2.2 单词 print 出现在位置 1
	  2.2.3 单词 int 出现在位置 1
最终倒排索引:
{
  "int": [
	{ docid: "file1.cpp", freqs: 3, locations: [1, 2, 4] },
	{ docid: "file2.cpp", freqs: 1, locations: [2] }
  ],
  "main": [
	{ docid: "file1.cpp", freqs: 1, locations: [1] }
  ],
  "return": [
	{ docid: "file1.cpp", freqs: 1, locations: [11] }
  ],
  "void": [
	{ docid: "file2.cpp", freqs: 1, locations: [1] }
  ],
  "print": [
	{ docid: "file2.cpp", freqs: 1, locations: [1] }
  ]
}

3.查询输入 int main
  3.1 分词结果：["int", "main"]。
  3.2 查找 int 和 main 的倒排列表：
  3.3 int 的倒排列表：file1.cpp、file2.cpp。
  3.4 main 的倒排列表：file1.cpp。
  3.5 计算交集：file1.cpp。
  3.6 输出结果
      file1.cpp freqs:3
      locations:1,2,4(数字可能不对应，重在看逻辑和执行流程)

*/



