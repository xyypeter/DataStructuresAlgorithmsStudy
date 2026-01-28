//为了解决力扣全排列输出限定的问题 
// 自己实现的全排列[1,2,3]
//                                       1 2 3
//                                  /      |       \
//                                 /       |        \
//                                /        |         \
//                              123       213        321
//                              / \       / \        / \
//                             /   \     /   \      /   \
//                            /     \   /     \    /     \
//                          123    132 213   231  321    312 
//
// 另一种实现全排列的代码，满足leetcode刷题测试用例，每个点都可以针对原有点进行选择
//                                         123
//                                     /    |    \
//                                    1     2     3
//                                   / \   / \    / \
//                                  2   3  1  3   1  2
//                                  |   |  |  |   |  |
//                                  3   2  3  1   2  1                        
// leetcode输出
//  1 2 3
//  1 3 2
//  2 1 3
//  2 3 1
//  3 1 2
//  3 2 1
//总结:
//    1.第一种全排列是：基于交换，leetcode的方式是基于选择
//    2.选择数字，vec实时的保存数字，回朔时删除数字
//    3.创建一个state[]状态数组用于记录元素的选择状态
//
#include <iostream>
#include <cmath>
#include <vector>
using namespace std;

int arr[] = { 1,2,3 };
const int N = 3;
bool state[N];  //记录所有元素是否被选择的状态，true:选择了 false:未选择
vector<int> vec;//保存实时数字

void func(int i) {
    if (i == N) {
        for (int value : vec) {
            cout << value << " ";
        }
        cout << endl;
    }else {
        for (int k = 0; k < N; ++k) {//k表示可选择的元素起始下标
            if (!state[k]) {
                state[k] = true;
                vec.push_back(arr[k]);
                func(i + 1);//i表示层数
                vec.pop_back();
                state[k] = false;
            }
        }
    }
}


int main(){
    func(0);
    return 0;
}

