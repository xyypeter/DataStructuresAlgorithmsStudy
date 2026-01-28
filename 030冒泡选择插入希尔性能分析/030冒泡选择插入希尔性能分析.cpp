// 030冒泡选择插入希尔性能分析
// 冒泡排序--->效率最低
// 选择排序--->效率次之
// 插入排序--->效率最高
// 希尔排序--->效率最高
// 插入排序的效率最好，尤其是在已经趋于有序的情况下，采用插入排序效率最高
// 一般中能数据量都采用希尔排序，选择合适的增量序列，效率已经非常不错，如果数据量比较大，可以选择高级的排序算法，如快速排序
//
#include <iostream>
#include <stdlib.h>
#include <time.h>
using namespace std;

// 冒泡排序算法
void BubbleSort(int arr[], int size)
{
	for (int i = 0; i < size - 1; i++) // 趟数  O(n) 
	{
		bool flag = false;
		for (int j = 0; j < size - 1 - i; j++)  // O(n)
		{
			if (arr[j] > arr[j + 1])
			{
				int tmp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = tmp;
				flag = true;
			}
		}

		if (!flag){
			return;
		}
	}
}

// 选择排序算法 O(n) * O(n) = O(n^2)   空间复杂度： O(1)   稳定性：不稳定    
// 5 5 3
void ChoiceSort(int arr[], int size)
{
	for (int i = 0; i < size - 1; i++)  // O(n)
	{
		int min = arr[i];
		int k = i;
		for (int j = i + 1; j < size; j++) // O(n)
		{
			if (arr[j] < min)
			{
				min = arr[j];
				k = j;
			}
		}
		// 找到后面剩余序列中的最小值，和开始位置的值进行交换
		if (k != i)
		{
			int tmp = arr[i];
			arr[i] = arr[k];
			arr[k] = tmp;
		}
	}
}

// 插入排序算法  时间复杂度: 最坏、平均 O(n^2)  最好：O(n)  空间：O(1)  稳定性：稳定的
void InsertSort(int arr[], int size)
{
	for (int i = 1; i < size; i++) // O(n)
	{
		int val = arr[i];
		int j = i - 1;
		for (; j >= 0; j--) // O(n)
		{
			if (arr[j] <= val)
			{
				break;
			}
			arr[j + 1] = arr[j];
		}
		arr[j + 1] = val;
	}
}

// 希尔排序
void ShellSort(int arr[], int size)
{
	for (int gap = size / 2; gap > 0; gap /= 2) 
	{
		for (int i = gap; i < size; i++)        // O(n)
		{
			int val = arr[i];
			int j = i - gap;
			for (; j >= 0; j -= gap)            // O(n)
			{
				if (arr[j] <= val)
				{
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
	const int COUNT = 100000;
	int* arr = new int[COUNT];
	int* brr = new int[COUNT];
	int* crr = new int[COUNT];
	int* drr = new int[COUNT];

	srand(time(NULL));

	for (int i = 0; i < COUNT; i++)
	{
		int val = rand() % COUNT;
		arr[i] = val;
		brr[i] = val;
		crr[i] = val;
		drr[i] = val;
	}

	clock_t begin, end;

	begin = clock();
	BubbleSort(arr, COUNT);
	end = clock();
	cout << "冒泡排序速度:" << (end - begin) * 1.0 / CLOCKS_PER_SEC << "s" << endl;

	begin = clock();
	ChoiceSort(brr, COUNT);
	end = clock();
	cout << "选择排序速度:" << (end - begin) * 1.0 / CLOCKS_PER_SEC << "s" << endl;

	begin = clock();
	InsertSort(crr, COUNT);
	end = clock();
	cout << "插入排序速度::" << (end - begin) * 1.0 / CLOCKS_PER_SEC << "s" << endl;

	begin = clock();
	ShellSort(drr, COUNT);
	end = clock();
	cout << "希尔排序速度:" << (end - begin) * 1.0 / CLOCKS_PER_SEC << "s" << endl;
}


