//题目：
// 实现字符串解析，将单词存入容器中，注意:要求移除标点符号 
//   
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

vector<string> parseWords(const string& text, char delimiter = ' ') {
    //阶段1:过滤标点
    string tempStr;
    for (const char& c : text) {
        if (!ispunct(c)) tempStr += c;//移除非字母数字字符
        //ispunct()函数：来自<cctype>，判断字符是否为标点（!isalnum() && !isspace()）
    }
    //阶段2：分词
    vector<string> result;
    istringstream iss(tempStr);       //字符串流化
    //字符串流istringstream,将字符串转化为输入流
    string word;
    while (getline(iss, word, delimiter)) {//按分隔符读取
        //getline的分隔符控制,第三参数可指定任意分隔符
        result.push_back(word);
    }
    return result;
}

vector<string> parseWordsTest(const string& text, char delimiter = ' ') {
    string tempStr;
    for (const char& c : text) {
        if (!ispunct(c)) tempStr += c;
    }
    vector<string> result;
    istringstream iss(tempStr);
    string word;
    while (getline(iss, word, delimiter)) {
        result.push_back(word);
    }
    return result;
}

int main() {
    string text = "This is a sample text,with some words! And punctuation.";
    char delimiter = ' ';
    vector<string> words = parseWords(text, delimiter);
    //string delimiters = " ,.!?;:";//可以设置为任意自定义分隔符，如逗号，分号
    //vector<string> words = parseWords(text, delimiters[0]);
    for (const string& str : words) {
        cout << str << endl;
    }
}
