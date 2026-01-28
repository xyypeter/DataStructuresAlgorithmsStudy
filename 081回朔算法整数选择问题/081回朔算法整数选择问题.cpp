//整数选择问题：
// 给定一组整数，从里面挑选出一组整数，让选择的整数的和，和剩下的整数的和的差最小
//
#include <iostream>
#include <cmath>
#include <vector>
using namespace std;

int arr[] = { 12,6,7,11,16,3,8 };               //原始数组
const int length = sizeof(arr) / sizeof(arr[0]);//原始数组长度
int x[length] = { 0 };           // 子集树辅助数组  记录节点走向左孩子还是右孩子，代表i节点被选择&未被选择
int bestx[length] = { 0 };       // 记录最优解(保存当前最优解的子集选择情况)
unsigned int mymin = 0xFFFFFFFF; // 记录最小的差值
int sum = 0;                     // 记录所选子集数字的总和
int r = 0;                       // 记录未选择数字的和

void func(int i) {
    if (i == length) {
        int result = abs(sum - r);
        if (result < mymin) {
            mymin = result;
            //需要记录一下差值最小的子集
            for (int j = 0; j < length; ++j) {
                bestx[j] = x[j];
            }
            //bestx[0] = x[0] = 1;  // 选择 12
            //bestx[1] = x[1] = 0;  // 不选 6
            //bestx[2] = x[2] = 0;  // 不选 7
        }
    }else {
        //第一步:父节点到左孩子(选择i节点)
        r -= arr[i];
        sum += arr[i];
        x[i] = 1;
        func(i + 1);
        //第二步:回朔后到右孩子(不选择i节点)
        r += arr[i];
        sum -= arr[i];
        x[i] = 0;
        func(i + 1);
        //第三步:左右孩子遍历完成后回朔到父节点
    }
}


int main(){
    //刚开始没有选择数字，所以未选择数字的总和等于所有数字相加之和
    for (int v : arr){
        r += v;
    }
    func(0);
    for (int i = 0; i < length; ++i) {
        if (bestx[i] == 1) {
            cout << arr[i] << " ";
        }
    }
    cout << endl;
    cout << "min:" << mymin << endl;
    return 0;
}

