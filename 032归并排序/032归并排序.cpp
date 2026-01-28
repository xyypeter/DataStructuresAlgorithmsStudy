// 032归并排序
// 采用分治思想，先进行序列划分，在进行元素的有序合并，在归的过程中进行数据合并，达到排序的效果
// 原始序列 62 99 38 75 81 40 51 60 14 36
// int mid=(0+9)/2=4
// (62 99 38   75 81)     (40 51 60 14 36)
// (62 99 38) (75 81)     (40 51 60) (14 36)
// (62 99) (38)  (75) (81)  (40 51)  (60) (14) (36)
// (62) (99)                (40) (51)
//
#include <iostream>
using namespace std;

// 归并过程函数  O(n)
void Merge(int arr[], int l, int m, int r, int* p)
{
	int idx = 0;
	int i = l;
	int j = m + 1;
	while (i <= m && j <= r) {//注意边界条件的判断
		if (arr[i] <= arr[j]) {
			p[idx++] = arr[i++];
		}
		else {
			p[idx++] = arr[j++];
		}
	}
	//当其中一部分添加完成后，剩余的单独添加
	while (i <= m) {
		p[idx++] = arr[i++];
	}
	while (j <= r) {
		p[idx++] = arr[j++];
	}
	//再把合并好的大段有序的结果，拷贝至原始arr数组[l,r]区间范围内
	for (i = l, j = 0; i <= r; i++, j++) {
		arr[i] = p[j];
	}
}

// 归并排序递归接口
void MergeSort(int arr[], int begin, int end, int* p)
{
	// 递归结束的条件
	if (begin >= end){
		return;
	}
	int mid = (begin + end) / 2;
	// 先递
	MergeSort(arr, begin, mid, p);
	MergeSort(arr, mid + 1, end, p);
	// 再归并  [begin, mid]  [mid+1, end] 把两个小段有序的序列，合并成大段有序的序列
	Merge(arr, begin, mid, end, p);
}

// 归并排序
void MergeSort(int arr[], int size)
{
	int* p = new int[size];
	MergeSort(arr, 0, size - 1, p);
	delete[]p;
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
	MergeSort(arr, 10);
    for (int v : arr) {
        cout << v << " ";
    }
    cout << endl;
}


