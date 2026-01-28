//八皇后问题(排列树解决问题):
// 在8×8格的国际象棋上摆放八个皇后，使其不能互相攻击，即任意两个皇后都不能处于同一行、同一列或同一斜线上，问一共有多少种摆法？？？
//

#include <iostream>
#include <cmath>
#include <vector>
using namespace std;

int countTotal = 0;

void swap(int arr[], int i, int j) {
    int tmp = arr[i];
    arr[i] = arr[j];
    arr[j] = tmp;
}

bool judg(int arr[], int i) {
    for (int j = 0; j < i; ++j) {
        if (i == j || arr[i] == arr[j] || abs(i - j) == abs(arr[i] - arr[j])) {
            return false;
        }
    }
    return true;
}

void func(int arr[],int i,int length) {
    if (i == length) {
        countTotal++;
        for (int j = 0; j < length; ++j) {
            cout << arr[j] << " ";
        }
        cout << endl;
    }else {
        for (int k = i; k < length; ++k) {
            swap(arr, i, k);
            if (judg(arr, i)) {
                func(arr, i + 1, length);
            }
            swap(arr, i, k);
        }
    }
}

int main()
{
    int arr[] = { 1,2,3,4,5,6,7,8 };
    //arr[0] = 1  // 第0行皇后在第1列
    //arr[1] = 2  // 第1行皇后在第2列
    //arr[2] = 3  // 第2行皇后在第3列
    //arr[3] = 4  // 第3行皇后在第4列
    //arr[4] = 5  // 第4行皇后在第5列
    //arr[5] = 6  // 第5行皇后在第6列
    //arr[6] = 7  // 第6行皇后在第7列
    //arr[7] = 8  // 第7行皇后在第8列
    int n = 8;
    func(arr, 0, n);
    cout << "countTotal=" << countTotal;
    return 0;
}
