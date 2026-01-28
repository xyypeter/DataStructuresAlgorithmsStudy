// 026冒泡排序
#include <iostream>
#include <stdlib.h>
#include <time.h>
using namespace std;

// 冒泡排序算法
// 特点：相邻元素两两比较，把值大的元素往下交换
// 缺点：数据交换的次数太多了
// 平均时间复杂度 O(n^2)
// 最好时间复杂度 O(n)
// 最坏时间复杂度 O(n^2)
// 空间复杂度：   O(1)   
// 稳定性:稳定
void BubbleSort(int arr[], int size) {
	for(int i = 0; i < size - 1; i++) {//一趟的处理  O(n)
		bool flag = false;
		for (int j = 0; j < size - 1 - i; j++) {//O(n)
			if (arr[j] > arr[j + 1]) {
				int temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
				flag = true;
			}
		}
		if (!flag) {
			return;//如果没有任何的数据交换，那么说明数据已经有序
		}
	}
}

int main()
{
	int arr[10];
	srand(time(NULL));//会将当前时间作为随机数生成器的种子。由于时间值是不断变化的，每次程序运行时随机数生成器得到新的种子，
	for (int i = 0; i < 10; i++){//这样 rand() 生成的随机数序列就不再是固定的，程序运行时的随机数会有所不同
		arr[i] = rand() % 100 + 1;
	}
	for (int v : arr){
		cout << v << " ";
	}
	cout << endl;
	BubbleSort(arr, 10);
	for (int v : arr){
		cout << v << " ";
	}
	cout << endl;
}

