// 059字符串KMP(三个科学家的名字)算法
#include <iostream>
#include <memory>
using namespace std;

//KMP算法的核心思想:
//字符适配后，主串的i不做回退操作，只回退字串的j,由于在任意一个字符时都有可能失配，所以KMP算法的关键就是给字串
//计算出一个next数组，里面存储的的是当前字符失配时，j要回退的位置，同理，也就是存储的当前字符前面的子串的公共前后缀的长度。
// 
//关键:
// 求出字串每一个字符前面串的公共前后缀的长度，放在next数组中(与子串的长度相同) -----怎么求出next数组？？？
//
//KMP算法求解子串的next数组
// 1.定义的next数组->子串的长度
// 2.j表示每一个字符的下标
// 3.k表示当前位置字符失配时回退的位置---->第j个字符前面字符串的最长的公共前后缀的长度
// 
// 当j=0,k=-1 next[0]=-1---->此处是很巧妙的处理（因为首字母前面无公共后缀,-1可以看作一个标志，推动i向后++）
//    i=0                          i=1
//    a b c d e f     二者均++   a  b c d e f
//    l m n                        l m n
//    j=next[0]=-1                 j=0
// 
// 当j=1,k=0 next[1]=0(1个字母也没有公共前后缀)
// .
// .
// .
// 当子串满足P0...Pk-1=Pj-k...Pj-1,前后缀对应的字符相当，那么next[j]=k(k为公共前后缀的长度)  （详细举例如下） 
// 0 1 2 3 4 5
// a b c a b x
// p0-p1=p3-p4
// 所以next[5]=2
//  第一部分                                              第三部分
// [P0...................Pk-1][k........................][Pj-k......................Pj-1][j.......................]
// 
// 已知P0...PK-1=Pj-k...Pj-1相等,那么next[j]=k;那么继续求解next[j+1]是多少？
// 1.当Pk==Pj的时候
// [P0...................Pk-1][k........................][Pj-k......................Pj-1][j....[j+1]..............]
// P0......Pk==Pj-k...Pj   next[j+1]=k+1;
// 
// 2.当Pk!=Pj的时候
// [P0...................Pk-1][k........................][Pj-k......................Pj-1][j....[j+1]..............]
// 只做K的回退操作,即k=next[k]
// 
// 关于公共前后缀的详细说明
//     子串:  a  b  c  a  b  c
// next数组: -1  0  0  0  1  2 
//                        |  |
//                        a  | 
//                           ab
//
//


//KMP的缺陷问题
// 原始分析子串
//     子串:  a  b  c  a  b  c
// next数组: -1  0  0  0  1  2 
//                        |  |
//                        a  | 
//                           ab
//当出现如下情况
//           i
// a b c a b d e f
// a b c a b c
//           j
// 当时到达j的位置,出现失配,i不动,j回退,由于next数组中的c对应的2，所以回退至第一个C的位置next[j] = k;
//           i
// a b c a b d e f
//       a b c a b c
//           k     j
// 但是此处不需比较应为必然不相等应该继续回退,优化如下:
//	j++;
//	k++;
//  next[j] = k;
//  将上述三行代码,优化为
//  j++;
//  k++;
//  if (str[k] == str[j]) {
//	  next[j] = next[k];
//  }else {
//	  next[j] = k;
//  }
//经过优化next数组将变为
//     子串:  a  b  c  a  b  c
// next数组: -1  0  0  0  0  0 (有问题)
// 因为a前面没有公共子串,回退至0,但是0处依然是a,所以继续回退,但是前面没有了，所以为-1
//     子串:  a  b  c  a  b  c
// next数组: -1  0  0 -1  0  0 
// 
// 
// 
// 代码优化如下
//                        
                           
int* getKMPNext(string str) {
	int size = static_cast<int>(str.size()); // 显式转换为 int
	int* next = new int[size];
	int j = 0;
	int k = -1;
	next[j] = k;
	while (j < size - 1) { // 使用 int 类型的 size
		//if (-1 == k || str[k] == str[j]) {
		//	j++;
		//	k++;
		//    next[j] = k;
		//}else {
		//	k = next[k];
		//}
		//KMP算法的优化
		if (-1 == k || str[k] == str[j]) {
			j++;
			k++;
			if (str[k] == str[j]) {
				next[j] = next[k];
			}else {
				next[j] = k;
			}
		}else {
			k = next[k];
		}
	}
	return next;
}

//时间复杂度 O(n+m) 空间复杂度 O(m)
int StringKMP(string s, string t){
	int i = 0;
	int j = 0;
	int* next = getKMPNext(t);       // 计算一个子串对应的next数组
	unique_ptr<int> ptr(next);       // delete操作
	cout << t << ":";
	for (int m = 0; m < t.size(); m++){
		cout << next[m] << " ";
	}
	cout << endl;
	int size1 = static_cast<int>(s.size());     
	int size2 = static_cast<int>(t.size());
	while (i < size1 && j < size2){  // O(n)
		if (-1 == j || s[i] == t[j]){// 如果首字母匹配失败，j == -1
			i++;
			j++;
		}else{
			j = next[j];// KMP的核心是不回退i，只回退j值 
		}
	}
	if (j == t.size()){ // 找到了
		return i - j;
	}else{
		return -1;
	}
}

int main()
{
	string s = "ABCDCABDEFGABDABD"; //"ABCDCABDEFG";  原始串称之为主串
	string t = "ABDABD";         //"ABD";          被搜索的串为字串或者模式串
	int pos = StringKMP(s, t);
	cout << pos << endl;

    return 0;
}

