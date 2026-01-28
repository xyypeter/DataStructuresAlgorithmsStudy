// 003奇偶数调整问题
// 整形数组，把偶数调整到数组的左边，把奇数调整到数组的右边
// 使用双指针法，左边p寻找奇数，右边q指针寻找偶数
#include <iostream>
using namespace std;

void OddEvenSwapping(int arr[], int size) {
    int* p = arr;
    int* q = arr + size - 1;  //以上时间复杂度为O(1)
    while (p < q) {           //外部的 while (p < q) 循环的总迭代次数最多是 n / 2
        // 移动 p，直到遇到奇数
        while (p < q && (*p & 0x1) == 0) {
            p++;
        }
        // 移动 q，直到遇到偶数
        while (p < q && (*q & 0x1) == 1) {
            q--;
        }
        // 交换 p 和 q 指向的元素
        if (p < q) {
            std::swap(*p, *q);  // 使用 std::swap 进行交换
            p++;
            q--;
        }
    }
}

int main()
{
    int arr[10] = { 0 };
    for (int i = 0; i < 10; i++) {
        arr[i] = rand() % 100;
    }
    for (int number : arr) {
        cout << number << " ";
    }
    cout << endl;
    OddEvenSwapping(arr,10);
    for (int number : arr) {
        cout << number << " ";
    }
    cout << endl;
}

