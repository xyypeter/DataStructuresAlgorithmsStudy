#include <iostream>
using namespace std;

//递归的核心思想
//形式上：函数自己调用自己
//数据规模N->数据规模N-1->数据规模N-2->.........->数据规模很小，小到问题的答案是已知的
//   100! ->100!=99!*100->99!=98!*99->.......->1!    
//递的过程是，不断降低问题规模的过程，归的过程是得到问题的答案后，回归的过程
//
//递归的应用场景：
//1.不管是什么样的数据规模，求解问题的方式是一样的
//2.不同规模的数据，其计算结果是有关系可寻的
// 
//递归函数注意事项：
//1.一定需要清楚知道递归函数的意义是什么，返回值，参数列表，它要完成什么功能！ 
//2.一定要有递归结束的条件，否则递归无休止的执行，最终导致栈溢出 
//  
//

int BinaryRecursiveSearch(int arr[], int i,int j,int val) 
{
    if (i > j) {
        return -1;
    }
    int mid = (i + j) / 2;
    if (arr[mid] == val) {
        return mid;
    }
    else if (arr[mid] > val) {
        return BinaryRecursiveSearch(arr, i, mid - 1, val);
    }
    else {
        return BinaryRecursiveSearch(arr, mid + 1, j, val);
    }
}

int main()
{
    int arr[] = { 12,4,56,7,89,31,53,75 };
    int size = sizeof arr / sizeof arr[0];
    cout << BinaryRecursiveSearch(arr, 0,size-1, 31) << endl;
}