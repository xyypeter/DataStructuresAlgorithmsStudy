#include <iostream>
using namespace std;

//小到大-》大根堆
//大到小-》小根堆
//
//1.从第一个非叶子节点开始，把二叉堆调整程一个大根堆,即从(n-1)/2号位元素开始到堆顶元素0，进行下称操作
//2.把堆顶元素和末尾元素进行交换，从堆顶开始进行下沉操作
//
//                   12
//               5         2
//          8        9  3       7  
//      11     6 
// 
//
// 时间复杂度：每一次下浮调整O(logn) 交换堆顶元素 O(n)  二者相乘为O(nlogn)
// 稳定性不稳定，举例如下：
//                   12
//               11       7
//            8      9  3    9 
//         5     6
// 父节点11的子节点9,由于11在前，不会继续向上，但是父节点7的子节点9，会向上和7交换
//                   12
//               11        9
//            8      9  3     7
//         5     6
// 这样造成，原本在第一个9之后的9，打乱原有顺序跑到第一个9之前，所以堆排序不稳定 
// 
// 
//堆的下浮调整
void siftDown(int arr[], int i, int size) {
    int val = arr[i];//记录调整元素
    while (i < size / 2) {//i下沉的幅度不能超过，最后一个有孩子的节点
        //可以写为while(i<=(size-1-1)/2)
        //为什么是size/2,因为size为元素个数，下标为size-1,
        //最后一个叶子节点的父节点为（(size-1)-1）/2,化简可得size/2-1,去掉等于，改为while(i<size/2)
        int child = 2 * i + 1;//节点的左孩子
        if (child + 1 < size && arr[child + 1] > arr[child]) {
            child = child + 1;//如果i节点的右孩子的值大于左孩子，child记录右孩子的下标
        }
        if (arr[child] > val) {
            arr[i] = arr[child];//孩子节点值向上移动
            i = child;          //i继续指向它的孩子，继续调整
        }
        else {
            break;//表明已经满足大根堆
        }
    }
    arr[i] = val;
}

//堆排序
void HeapSort(int arr[], int size) {
    int n = size - 1;
    //从第一个非叶子节点
    for (int i = (n - 1) / 2; i >= 0; i--) {
        siftDown(arr, i, size);//以上述二叉树为例子,依次下浮调整节点为8 2 5 12
    }
    //上述执行完之后，大根堆已形成

    //堆顶元素和末尾元素进行交换，从堆顶开始进行下沉操作
    for (int i = n; i > 0; i--) {
        int tmp = arr[0];
        arr[0] = arr[i];
        arr[i] = tmp;
        siftDown(arr, 0, i);//第三参数，参与调整的元素个数
    }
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
    HeapSort(arr, 10);
    for (int v : arr){
        cout << v << " ";
    }
    cout << endl;
}

