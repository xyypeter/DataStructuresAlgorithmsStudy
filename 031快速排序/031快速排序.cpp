// 031快速排序(数据越乱越快)
// 冒泡排序的升级算法
// 1.每次选择基准数，把小于基准数的放在基准数的左边，把大于基准数得到放在基准数的右边,
// 采用“分治思想”处理剩余的序列元素,直到整个序列变为有序序列
// 
// 算法效率提升************************************************
// 1.对于趋于有序的序列采用插入排序(随着快排算法的执行，数据越来越趋于有序，在一定范围内可以使用插入排序，比如元素个数小于某个条件)
// 2.三数取中法，旨在挑选合适的基准数，防止快排退化为冒泡排序
// 
//
// 原始序列 46 8 76 10 38 7 68 32 65 53
//          L                        R
// 步骤如下：
// 1.选取基准数 val=arr[L]=46
// 2.从R开始往前找第一个小于val的数字，放到L的地方L++
//   32 8 76 10 38 7 68 32 65 53
//      L                R
// 3.从L开始往前找第一个大于val的数字，放到R的地方R--
//   32 8 76 10 38 7 68 76 65 53
//         L         R
// 4.重复上述的过程，直到L=R(循环条件为L<R)
//                L
//   32 8 7 10 38 46 68 76 65 33
//                R
//

//快读排序不稳定 5 7 7 3 2
// 
//一次快排处理   平均时间复杂度：每一层是O(n) * 二叉树高度O(logn) = O(nlogn)，同时也是最好的时间复杂度    
//              平均空间复杂度：O(logn) 递归的深度所占用的栈内存
//最坏情况的例子,处理已经有序的序列：1 2 3 4 5 6 7 8 9 10  O(n^2)
//

#include <iostream>
#include <stdlib.h>
#include <time.h>
using namespace std;

// 快排分割处理函数
int Partation(int arr[], int l, int r) {
    // 优化点二：选择基准数的优化：“三数取中”法   arr[l]   arr[r]   arr[(l+r)/2]  
    int val = arr[l];
    while (l < r) {
        while (l < r && arr[r] > val) {//从R开始向前寻找第一个小于val的数字
            r--;
        }
        if (l < r) {
            arr[l] = arr[r];           //将数据覆盖至L处
            l++;                       //执行L++
        }
        while (l < r && arr[l] < val) {//从L开始往后找第一个大于val的数字
            l++;
        }
        if (l < r) {
            arr[r] = arr[l];           //将数据覆盖至R处
            r--;                       //执行R--
        }
    }
    arr[l] = val;                      //L=R的位置，就是存放基数的位置
    return l;
}

//快排的递归接口
void QuickSortRecursion(int arr[], int begin, int end){
    if (begin >= end) {//快递递归结束的条件
        return;
    }
    // 优化点一：当[begin, end]序列的元素个数小到指定数量，采用插入排序
    //if (end - begin <= 50)
    //{
    // InsertSort(arr, begin, end);
    //return;
    //}
    int pos = Partation(arr, begin, end);   // 在[begin, end]区间的元素做一次快排分割处理
    QuickSortRecursion(arr, begin, pos - 1);// 对基准数的左边和右边的序列，再分别进行快排
    QuickSortRecursion(arr, pos + 1, end);
}

// 快速排序
void QuickSort(int arr[], int size)
{
    return QuickSortRecursion(arr, 0, size - 1);
}

int main()
{
    int arr[10];
    srand(time(NULL));
    for (int i = 0; i < 10; i++){
        arr[i] = rand() % 100 + 1;
    }

    for (int v : arr){
        cout << v << " ";
    }
    cout << endl;
    QuickSort(arr,10);
    for (int v : arr){
        cout << v << " ";
    }
    cout << endl;
}
