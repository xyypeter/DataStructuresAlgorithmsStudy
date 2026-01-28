//挑选数字：有一组整数，请挑选出一组数字，让他们的和等于指定的值，存在解打印，不存在打印
#include <iostream>
#include <cmath>
#include <vector>
using namespace std;

//示例1---子集树求解法
int arr1[] = { 4,8,12,16,7,9,3 };
const int length1 = sizeof(arr1) / sizeof(arr1[0]);
int number1 = 18;
vector<int> x1;  //记录选择的数字
int sum1 = 0;    //记录所选择数字的和
int r1 = 0;      //记录未处理的数字的和(切记不要混淆：：：未处理(后续没有进行操作的元素)和未选择(自顶向下1的选择0的未选择))

//子集树解决方式
void func1(int i) {
	if (i == length1) {
		if (sum1 != number1) {
			return;
		}
		for (int v : x1) {
			cout << v << " ";
		}
		cout << endl;
	}
	else {
		r1 -= arr1[i];
		if (sum1 + arr1[i] <= number1) {
			sum1 += arr1[i];
			x1.push_back(arr1[i]);
			func1(i + 1);
			sum1 -= arr1[i];
			x1.pop_back();
		}
		if (sum1 + r1 >= number1) {
			func1(i + 1);
		}
		r1 += arr1[i];
	}
}

//示例2---穷举法
//假设原始序列为4，5，6，7  number=18(不允许选择重复选择元素的情况)
// 1.情况1
//                          4
//                        / | \
//                       5  6  7
//                      / \ |
//                     6  7 7
//                     |
//                     7   
//                        
// 2.情况2
//                          5
//                         / \
//                        6   7
//                        |
//                        7
// 
// 3.情况3        
//                          6
//                         /
//                         7
// 4.情况4
//                          7
//

int arr2[] = { 4,8,12,16,7,9,3 };
const int length2 = sizeof(arr2) / sizeof(arr2[0]);
int number2 = 18;
vector<int> vec2; //存放选择的数字

void func2(int i, int number) {
	if (number == 0) {
		for (int v : vec2){
			cout << v << " ";
		}
		cout << endl;
	}
	else {
		//以当前节点开始，把剩余元素的孩子节点生成
		for (int k = i; k < length2; ++k) {
			//当number大于等于第k个元素，才能继续执行，必须此时需要9，结果下一项为13，无意义不执行
			if (number >= arr2[k]) {
				vec2.push_back(arr2[k]);
				//不允许重复选择元素
				func2(k + 1, number - arr2[k]);
				//允许重复选择元素
				//func2(k, number - arr2[k]);
				vec2.pop_back();
			}
		}
	}
}

int main() {
	cout << "示例1" << endl;
	for (int v : arr1) {
		r1 += v;
	}
	func1(0);

	cout << "示例2" << endl;
	func2(0, number2);

	return 0;
}
