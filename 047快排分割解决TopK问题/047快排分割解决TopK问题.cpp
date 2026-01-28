// 047快排分割解决TopK问题

// 原始序列为 64 45 52 80 66 68 0 2 18 75
//            i                       j
// 确定基准数 64，j从右向左寻找小于64的值,18将放置i的位置
// 18 45 52 80 66 68 0 2 18 75
// i                      j
// i++,寻找大于64的元素，80-放置j的位置，j--
// 18 45 52 80 66 68 0 2 80 75
//          i             j
// 依次重复.....最终结果为
// 18 45 52 2 0 64 68 66 80 75
//              i
//              j
// 最终返回下标5的位置
// 
// 假设寻找前5小的，意味着寻找64坐标的元素即可
// 
// 再次假设寻找前3小的元素，再次对前半部分执行一次快排分割，以18为基准数
// 
// 0 2 18 52 45(由此确定前三小的元素为，0 2 18)
// 
// 平均时间复杂度计算：
// sum=N+N/2+N/4+.......+1  数列求和   2N  所以时间复杂度为O(n)
// 
// 最坏时间复杂度   1 2 3 4 5 6 7 8 ，此种情况下，每次只能减少1个，时间复杂度变为O(n^2),所以需要考虑优化
// 

#include <iostream>
using namespace std;

// 快排分割函数(寻找小的)
int minPartation(int arr[], int begin, int end){
    int val = arr[begin];
    int i = begin;
    int j = end;
    while (i < j) {
        while (i < j && arr[j] > val) j--;
        if (i < j) {
            arr[i] = arr[j];
            i++;
        }
        while (i < j && arr[i] < val) i++;
        if (i < j) {
            arr[j] = arr[i];
            j--;
        }
    }
    arr[i] = val;
    return i;
}

// 快排分割函数(寻找大的)
int maxPartation(int arr[], int begin, int end) {
    int val = arr[begin];
    int i = begin;
    int j = end;
    while (i < j) {
        while (i < j && arr[j] < val) j--;
        if (i < j) {
            arr[i] = arr[j];
            i++;
        }
        while (i < j && arr[i] > val) i++;
        if (i < j) {
            arr[j] = arr[i];
            j--;
        }
    }
    arr[i] = val;
    return i;
}

// 求top k的函数
void SelectTopK(int arr[], int begin, int end, int k){
    int pos = minPartation(arr, begin, end);
    if (pos == k - 1) {
        return;
    }
    else if (pos > k - 1) {
        SelectTopK(arr, begin, pos - 1, k);
    }
    else {
        SelectTopK(arr, pos + 1, end, k);
    }
}

int main(){
    int arr[] = { 64, 45, 52, 80, 66, 68, 0, 2, 18, 75 };
    int size = sizeof arr / sizeof arr[0];
    // 求值最小的前3个元素
    int k = 3;
    SelectTopK(arr, 0, size - 1, k);
    for (int i = 0; i < k; i++){
        cout << arr[i] << " ";
    }
    cout << endl;
    return 0;
}

