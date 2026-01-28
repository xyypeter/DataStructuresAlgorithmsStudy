#include <iostream>
using namespace std;
//题目分析：
//给定一个数组nums和一个值val，需要在原地移除所有数值等于val的元素，并返回移除后数组的新长度
//要求1：不要使用额外的数组空间，必须使用O(1)额外空间并原地修改输入数组
//要求2：元素的顺序可以改变，你不需要考虑数组中超出新长度后面的元素
//示例 
// nums={3,2,2,3},val=3
// 输出2.num[2,2]
// 总结删除了指定元素，且将不等于val移动左边
//

//版本1 双指针
int removeElement1(int* nums, int numsSize, int val) {
    int* p = nums;
    int* q = nums + numsSize - 1;
    while (p <= q) {
        if (*q == val) {
            q--;
            continue;
        }
        if (*p == val) {
           *p = *q;
            q--;
        }
        else {
            p++;
        }
    }
    return p - nums;
}

//版本2
int removeElement2(int* nums, int numsSize, int val) {
    int p = 0;                          // 使用单一指针 p
    for (int i = 0; i < numsSize; ++i) {
        if (nums[i] != val) {
            nums[p++] = nums[i];        // 将不等于 val 的元素移到前面
        }
    }
    return p; 
}


int main()
{
    int arr[10] = { 0 };
    for (int i = 0; i < 10; i++) {
        arr[i] = i+10;
    }
    for (int number : arr) {
        cout << number << " ";
    }
    cout << endl;
    
    //int result=removeElement1(arr, 10, 10);
    int result = removeElement2(arr, 10, 10);
    for (int number : arr) {
        cout << number << " ";
    }
    cout << endl;
    cout << "result=" << result;
}

