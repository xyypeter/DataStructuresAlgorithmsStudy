//分治算法归并排序
//原始序列 41 67 34 0 69 24 78 58 62 64 5
//算法思想演示如下                        
//                                       i=0                          j=10    mid=(i+j)/2=5
//                                       41 67 34 0 69 24 78 58 62 64 5  
//                                                       /\
//                                                      /  \
//                                                     /    \
//                                                    /      \
//                                                   /        \    
//                                       41 67 34 0 69 24   78 58 62 64 5 
//                                               /\                 /\
//                                              /  \               /  \
//                                             /    \             /    \
//                                            /      \           /      \
//                                           /        \         /        \
//                                       41 67 34   0 69 24   78 58 62    64 5
//                                          /\          /\         /\       /\
//                                         /  \        /  \       /  \     64 5
//                                    41 67    34     0 69  24  78 58  62
//                                       /\            /\        /\
//                                     41  67         0 69      78 58
// 
//  直到划分到子问题剩下一个元素，认为已经是有序的，然后向上回朔，合并子问题的解(详细结果查看---分治算法归并排序最终结果.png)
// 
//
//

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void merge(vector<int>& vec, int low, int high, int mid) {
    //定义额外的辅助控件，存储合并子问题的有序数组
    vector<int> tmp;
    tmp.reserve(high - low + 1);
    int i = low;    //[low,mid]
    int j = mid + 1;//[mid+1,high]
    while (i <= mid && j <= high) {
        if (vec[i] > vec[j]) {
            tmp.push_back(vec[j++]);
        }else {
            tmp.push_back(vec[i++]);
        }
    }
    while (i <= mid) {
        tmp.push_back(vec[i++]);
    }
    while (j <= high) {
        tmp.push_back(vec[j++]);
    }
    //核心步骤---将tmp里面的元素-》原始数组中
    for (int k = low; k <= high; ++k) {
        vec[k] = tmp[k - low];
    }
}

void merageSort(vector<int>& vec, int i,int j) {
    if (i >= j) {
        return;
    }
    //首先划分子问题，降低问题规模
    //假设最开始传入                   [0,9]
    //                                 /\
    //                                /  \
    //                               /    \
    //                       [0,4] mid=2  [5,9] mid=7                  
    //                       [0,2] mid=1  [5,7] mid=6  
    //                       [0,1] mid=0  [5,6] mid=5  
    //                          return       return
    //
    int mid = (i + j) / 2;
    merageSort(vec, i, mid);
    merageSort(vec, mid + 1, j);
    //向上回朔，回朔过程中合并子问题的解
    merge(vec, i, j, mid);
}

int main(){
    vector<int> vec;
    for (int i = 0; i <= 10; ++i) {
        vec.push_back(rand() % 100);
    }
    cout << "原始序列 ";
    for (int value : vec) {
        cout << value << " ";
    }
    cout << endl;
    //分治算法归并排序
    merageSort(vec, 0, vec.size() - 1);
    cout << "归并序列 ";
    for (int value : vec) {
        cout << value << " ";
    }
    cout << endl;
    return 0;
}


