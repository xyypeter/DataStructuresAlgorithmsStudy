// 027选择排序.

#include <iostream>
#include <stdlib.h>
#include <time.h>
using namespace std;

// 选择排序算法
// 特点：每次在剩下的元素中选择最小的元素，和当前元素进行交换(每一趟找到最小放在开头,第一次假设最小值为头元素)
// 缺点：相对于冒泡排序，交换的次数少了，但是比较的次数依然很多
// 
// 平均时间复杂度 O(n^2)
// 最好时间复杂度 O(n^2)
// 最坏时间复杂度 O(n^2)
// 空间复杂度：   O(1)   
// 稳定性:不稳定 
//
// 65 66 90 40 62 77 62 48 34 14
// 14 66 90 40 62 77 62 48 34 65
// 14 34 90 40 62 77 62 48 66 65
//........

void ChoiceSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {    //O(n)
        int min = arr[i];
        int k = i;
        for (int j = i + 1; j < size; j++) {//O(n)，开始寻找最小,并记录
            if (arr[j] < min) {
                min = arr[j];
                k = j;
            }
        }
        //找到后面剩余序列中的最小值，和开始位置的值进行交换
        if (k != i) {
            int temp = arr[i];
            arr[i] = arr[k];
            arr[k] = temp;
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
    ChoiceSort(arr, 10);
    for (int v : arr) {
        cout << v << " ";
    }
    cout << endl;
}

