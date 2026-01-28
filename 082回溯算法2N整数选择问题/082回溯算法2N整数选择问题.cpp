//整数选择问题：
// 给定2n个整数，从里面挑选出n个整数，让选择的整数的和，和剩下的整数的和的差最小
//

#include <iostream>
#include <cmath>
#include <vector>
using namespace std;


int arr[] = { 12,6,7,11,16,3,8,4};
const int length = sizeof(arr) / sizeof(arr[0]);
vector<int> x;                    // 记录子集中选择的元素
vector<int> bestx;                // 记录最优解
int sum = 0;                      // 记录子集中所选数字的和
int r = 0;                        // 记录未选择数字的和
unsigned int minval = 0xFFFFFFFF; // 记录最小差值
//优化部分
int leftcnt = length;             // 记录未处理的数字的个数
//用于优化测试，最终的代码可以不用
int cnt = 0;                      // 记录遍历的子集的个数，用于测试

void func1(int i) {
    if (i == length) {
        cnt++;
        if (x.size() != length / 2) {
            return;
        }
        int result = abs(sum - r);
        if (result < minval) {
            minval = result;
            bestx = x;
        }
    }else {
        sum += arr[i];
        r -= arr[i];
        x.push_back(arr[i]);
        func1(i + 1);

        sum -= arr[i];
        r += arr[i];
        x.pop_back();
        func1(i + 1);
    }
}

//减枝优化(目的是减少无效的操作)
void func2(int i) {
    if (i == length) {
        cnt++;
        if (x.size() != length / 2) {
            return;
        }
        int result = abs(sum - r);
        if (result < minval) {
            minval = result;
            bestx = x;
        }
    }
    else {
        leftcnt--;
        //优化1
        //减枝操作，提高算法效率，选择数字的前提：还未选择够n个整数
        if (x.size() < length / 2) {//
            sum += arr[i];
            r -= arr[i];
            x.push_back(arr[i]);
            func2(i + 1); //遍历i的左孩子，表示选择i号位元素
            sum -= arr[i];
            r += arr[i];
            x.pop_back();
        }
        //优化2:右孩子可不可以进行减枝操作？
        //已选择的数字个数+未来能选择的所有的数字个数(i+1,i+2,i+3...n)>=n个元素
        if (x.size() + leftcnt >= length / 2) {
            func2(i + 1);     //遍历i的右孩子，表示不选择i号位元素
        }   
        //当前i节点已处理完成，回朔到其父节点
        leftcnt++;
    }
}

int main(){
    for (int v : arr) {
        r += v;
    }
    cout << "示例1" << endl;
    func1(0);
    for (int v : bestx){
        cout << v << " ";
    }
    cout << endl;
    cout << "示例1min:" << minval << endl;
    cout << "示例1cnt:" << cnt << endl;

    cout << "示例2" << endl;
    cnt = 0;
    func2(0);
    for (int v : bestx) {
        cout << v << " ";
    }
    cout << endl;
    cout << "示例2cnt:" << cnt << endl;

    return 0;
}

