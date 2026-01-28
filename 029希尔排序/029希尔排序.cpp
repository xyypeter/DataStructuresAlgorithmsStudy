// 028插入排序:可以看作对插入排序的优化
#include <iostream>
#include <stdlib.h>
#include <time.h>
using namespace std;

// 平均时间复杂度 O(n^1.3)
// 最好时间复杂度 O(n)
// 最坏时间复杂度 O(n^2)
// 空间复杂度：   O(1)   
// 稳定性:不稳定(将值相同的数据，放在不同的组内，将排序好的后端元素，调整至前端) 

// 希尔排序对数据进行分组排序
// int gap=size/2; 10/2=5(组),举例如下
// 25 40 25 9 32 87 41 3 40 31
// 第一组：25  87
// 第二组：40  41
// 第三组：25  3
// 第四组：9   40 
// 第五组：32  31
// 每个组队进行插入排序
// 经过一次的调整之后，
// 25 40 3 9 31 87 41 25 40 32
// 
// gap=gap/2; 5/2=2(组);
// 第一组：25  3  31  41  40
// 第二组：40  9  87  25  32 
// 再次经过一次调整之后
// 3 9 25 25 31 32 40 40 41 87
// 
// gap=gap/2; 2/2=1(组);
// 3 9 25 25 31 32 40 40 41 87
// 直至 gap=gap/2; 1/2=0(组);

void ShellSort(int arr[], int size) {
    for (int gap = size / 2; gap > 0; gap /= 2) {//此处二分法数据规模很小，实践复杂度忽略
        for (int i = gap; i < size; i++) {//O(n)
            int val = arr[i];
            int j = i - gap;
            for (; j >= 0; j-=gap) {      //O(n)
                if (arr[j] <= val) {
                    break;
                }
                arr[j + gap] = arr[j];
            }
            arr[j + gap] = val;
        }
    }
}

int main()
{
    int arr[10];
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        arr[i] = rand() % 100 + 1;
    }
    for (int v : arr) {
        cout << v << " ";
    }
    cout << endl;
    ShellSort(arr, 10);
    for (int v : arr) {
        cout << v << " ";
    }
    cout << endl;
}

