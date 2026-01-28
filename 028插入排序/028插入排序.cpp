// 028插入排序
#include <iostream>
#include <stdlib.h>
#include <time.h>
using namespace std;

//核心思想：25 40 25 9 32 87 41 3 40 31(以32为例子)
//每一次会将32之前的元素当作以排序好的有序序列，然后将32按照有序的方式插入前边

// 重点：如果数据趋于有序，那么插入排序是所有排序算法中，效率最高的排序算法
// 在基础排序算法中，插入排序>冒泡排序和选择排序
// 平均时间复杂度 O(n^2)
// 最好时间复杂度 O(n)
// 最坏时间复杂度 O(n^2)
// 空间复杂度：   O(1)   
// 稳定性:稳定 
//
// 25 40 25  9 32 87 41 3 40 31  默认第一个元素有序，从第二个元素开始插入排序，在前边(25)找第一个小于等于40的数字，25 40已经有序）
// 25 40 25  9 32 87 41 3 40 31  在前边(25,40)中找第一个小于等于25的数字）
// 25 25 40  9 32 87 41 3 40 31  在前边(25,25,40)中找第一个小于等于9的数字）
// 9  25 25 40 32 87 41 3 40 31  在前边(9,25,25,40)中找第一个小于等于32的数字,25即满足）
// 9  25 25 32 40 87 41 3 40 31
//

void InsertSort(int arr[], int size) {
    for (int i = 1; i < size; i++) {
        int val = arr[i];
        int j = i - 1;   //表示第i个元素，之前的有序序列的最后一个元素(从后向前)
        for (; j >= 0; j--) {
            if (arr[j] <= val) {
                break;
            }
            arr[j + 1] = arr[j];
        }
        arr[j + 1] = val;
    }
}

void InsertSorttest(int arr[], int size) {
    for (int i = 1; i < size; i++) {
        int val = arr[i];// val=25
        int j = i - 1;   // j=1
        for (; j >= 0; j--) {
            if (arr[j] <= val) {
                break;
            }
            arr[j + 1] = arr[j];//将第三个25覆盖为40
        }
        arr[j + 1] = val;//当j=0 即arr[0]=25<=25,满足条件arr[j] <= val，执行break,将val=25,覆盖至arr[1]=25
    }
}

int main()
{
    int arr[10];
    srand(time(NULL));
    //会将当前时间作为随机数生成器的种子。由于时间值是不断变化的，所以每次程序运行时，
    //随机数生成器都会得到一个新的种子，这样 rand() 生成的随机数序列就不再是固定的，程序运行时的随机数会有所不同
    for (int i = 0; i < 10; i++) {
        arr[i] = rand() % 100 + 1;
    }
    for (int v : arr) {
        cout << v << " ";
    }
    cout << endl;
    InsertSort(arr, 10);
    for (int v : arr) {
        cout << v << " ";
    }
    cout << endl;
}

