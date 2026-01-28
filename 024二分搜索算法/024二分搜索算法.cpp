#include <iostream>
using namespace std;
//二分搜索算法，有序的序列中使用二分搜索算法
//本质是二叉搜索树(BST)，实际上就是对BST树，从根几点开始搜索的过程，每一次搜索只会沿着一条路径搜索下去
//时间复杂度为O(log n)
//第0层根节点：2^(1-1)=2^0=1
//第1层根节点：2^(2-1)=2^1=2
//第2层根节点：2^(3-1)=2^2=4
//第3层根节点：2^(4-1)=2^3=8
//........
//2^0+2^1+2^2+...+2^(L-1)=n   //L表示树的层数  n表示数据规模
//2^(L-1)=n   L=log n
int BinarySearch(int arr[], int size, int val) {
    int first = 0;
    int last = size - 1;
    while (first <= last) {
        int mid = (first + last) / 2;
        if (arr[mid] == val) {
            return mid;
        }
        else if (arr[mid] > val) {
            last = mid - 1;
        }
        else {
            first = mid + 1;
        }
    }
    return -1;
}

int main()
{
    int arr[] = { 12,4,56,7,89,31,53,75 };
    int size = sizeof arr / sizeof arr[0];
    cout << BinarySearch(arr, size, 31) << endl;
}

