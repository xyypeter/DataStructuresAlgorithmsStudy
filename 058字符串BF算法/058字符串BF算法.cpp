// 058字符串BF算法(暴力搜索算法)
#include <iostream>
#include <memory>
using namespace std;
//暴力搜索，逐个对比
//第一次
// ABCDCABDEFG
// ABD
//第二次
// ABCDCABDEFG
//  ABD
//第三次
// ABCDCABDEFG
//   ABD
//第四次
// ABCDCABDEFG
//    ABD
//第五次
// ABCDCABDEFG
//     ABD
//第六次
// ABCDCABDEFG
//      ABD

//BF算法缺陷
//若主串长度为n,字串长度为m,时间复杂度为 O(n*m)  m每次都需要比较m次
//存在问题如下
/*
i=0               i=1               i=2            i=1                i=2
A B CDCABDEFG   A B CDCABDEFG   A B CDCABDEFG    A B CDCABDEFG    A B C D CABDEFG                
A B D           A B D           A B D              A BD               A B D
j=0               j=1               j=2            j=0                j=0 

有无意义比较的过程，比如第三次主串C和子串D不等，进入下一步之后，会拿主串的B和子串的A进行比较，C和D不适配之前，之前的字符肯定是适配的
现在错位了，必然不相等，所以第四次判断无意义，必然是不等的结果

总结:
BF算法中对于字串的形状没有做任何的分析，导致匹配过程中做了很多无效的匹配操作(明知匹配不成功依然要判断)，导致算法效率低下
所以应该优化，让匹配过程中的主串i不用回退，提高算法效率------>kmp算法的核心思想

*/
//时间复杂度O(n*m)
int StringBF(string s, string t) {
	int i = 0;
	int j = 0;
	while (i < s.size() && j < t.size()) {//O(n)
		if (s[i] == t[j]) {
			i++;
			j++;
		}else {
			i = i - j + 1;//复位i,指向之前开始匹配字符的下一个字符O(m)
			j = 0;
		}
	}
	if (j == t.size()) {
		return i - j;
	}else {
		return -1;
	}
}

int main()
{
	string s = "ABCDCABDEFG"; //"ABCDCABDEFG";  原始串称之为主串
	string t = "ABD";         //"ABD";          被搜索的串为字串或者模式串

	//子串在主串里面的搜索过程/操作也称作模式匹配
	int pos = StringBF(s, t);
	cout << pos << endl;

}

