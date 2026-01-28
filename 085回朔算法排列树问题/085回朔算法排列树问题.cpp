//解空间-排列树代码
//举例:1 2 3 4
//                                     （1  2  3  4）
//                                     /  |      |  \
//                                    /   |      |   \
//                                   /    |      |    \
//                                  /     |      |     \
//                             1(234)  2(134)  3(214)  4(231)  第一个位置
//                            /  |  \
//                           /   |   \
//                          /    |    \ 
//                         /     |     \
//                       12(34) 13(24) 14(32) 第二个位置
//                       /   \
//                      /     \
//                     /       \
//                    /         \
//                   /           \
//                 1234         1243  第三个位置
//                   |            |
//                   |            |
//                   |            |
//                 1234          1243   
// 
//总结:
//  1.一个叶子节点就代表了原序列的一种排列的可能
//  2.所有叶子节点综合，就是原序列的全部排列方式 
// 
//
//
#include <iostream>
#include <cmath>
#include <vector>
using namespace std;

void swap(int arr[], int i, int j) {
    int tmp = arr[i];
    arr[i] = arr[j];
    arr[j] = tmp;
}

void func(int arr[], int i, int length) {
    if (i == length) {
        for (int j = 0; j < length; ++j) {
            cout << arr[j] << " ";
        }
        cout << endl;
    }else {
        //从当前节点进入它的孩子节点中，生成i节点的所有孩子节点
        //                                      1  2  3  4
        //                                     /  |      |  \
        //                                    /   |      |   \
        //                                   /    |      |    \
        //                                  /     |      |     \
        //                               1234    2134   3214   4231 
        for (int k = i; k < length; ++k) {
            swap(arr, i, k);        //使用当前元素i和后边未知元素k进行交换
            func(arr, i + 1,length);//开始递归i节点的一个孩子
            swap(arr, i, k);        //当一个孩子完成后，回朔至父节点时，需要将数组交换回原貌
        }
    }
}

int main(){
    int arr[] = { 1,2,3,4 };
    int length = sizeof(arr) / sizeof(arr[0]);
    func(arr, 0, length);
    return 0;
}




