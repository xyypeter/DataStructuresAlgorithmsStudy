//求大数的topK问题：限制 O(n) 线性时间复杂度
// 1.大根堆(堆顶的元素值最大)/小根堆(堆顶的元素值最小)---优先级队列
// 2.快排的划分函数
// 
//方法一示例:
// 10万个整数，值最大的第10个元素 或者 前10个元素 (值最大->小根堆  值最小->大根堆 )
// 思路:取最开始的前k个元素，组成一个小根堆，k+1~10W个元素cur
//     若top>cur   ->表示比我堆顶的元素都小，证明现在小根堆中的K个元素最大
//     若top<cur   ->堆顶出堆，cur入堆
//     最终得出，堆顶元素就是第10大的，整个堆的元素就是前10大的
//
//时间复杂度分析   O(n)*O(log k)=O(n),因为所有的元素需要遍历一遍为n,堆内元素的调整为log k
// 
//方法二示例:
//                                            5  24 34 0 41 69 78 58 62 64 67
//                                                       /\
//                                                      /  \
//                                                     /    \
//                                                    /      \
//                                                   /        \
//                                              5 24 34 0      69 78 58 62 64 67   
//                                处理后的结果   0 5 34 24      67 64 58 62 69 78
//                                               /\                        /\
//                                              /  \                      /  \
//                                             /    \                    /    \
//                                            /      \                  /      \
//                                           /        \                /        \
//                                          0         34 24      67 64 58 62    78 
//                                      处理后的结果   24 34      62 64 58 67
//                                                        /               /                     
//                                                       24              /
//                                                                      /
//                                                                     /
//                                                                    /
//                                                                 62 64 58
//                                              处理后的结果        58 62 64
//                                                                    /\
//                                                                  58  64  
// 基准数41的位置可以表示为，第个5小，第7个大的，找出前k个大小不需要排序
// 假设现在寻找第K大的元素，实际寻找的是length-k的位置
//     当 l == length - k 表示已经找到
//     若 l > length - k,则表示在左半部分需要继续寻找，l > length - k,则表示在右半部分继续寻找
// 
//

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

//快速排序分割函数 partation意为分割
int partation(vector<int>& vec, int i, int j) {
    int val = vec[i];
    int l = i;
    int r = j;
    while (l < r) {
        while (l < r && vec[r] >= val) {//从右向左，寻找第一个比val小的
            r--;
        }
        if (l < r) {
            vec[l] = vec[r];//将右边小的数移动到左边覆盖
            l++;
        }
        while (l < r && vec[l] < val) {//从左向右，寻找第一个比valda的
            l++;
        }
        if (l < r) {
            vec[r] = vec[l];
            r--;
        }
    }
    vec[l] = val;//基准数回归
    return l;
}

//找第k大的
int max_select_topk(vector<int>& vec, int i, int j, int k) {
    int pos = partation(vec, i, j);//pos表示基准数的位置
    if (pos == vec.size() - k) {
        return pos;
    }else if (pos < vec.size() - k) {
        return max_select_topk(vec, pos + 1, j, k);
    }else {
        return max_select_topk(vec, i, pos-1, k);
    }
}

//找第k小的
int min_select_topk(vector<int>& vec, int i, int j, int k) {
    int pos = partation(vec, i, j);
    if (pos == k - 1) {
        return pos;
    }else if (pos < k - 1) {
        return min_select_topk(vec, pos + 1, j, k);
    }else {
        return min_select_topk(vec, i, pos-1, k);
    }
}

int main(){
    vector<int> vec;
    for (int i = 0; i < 20l; ++i) {
        vec.push_back(rand() % 100);
    }
    cout << "原始序列 ";
    for (int value : vec) {
        cout << value << " ";
    }
    cout << endl;
    //寻找第6个大的元素
    int pos = max_select_topk(vec, 0, vec.size() - 1, 6);
    cout << "第topk大的:" << vec[pos] << endl;
    cout << "找大序列 ";
    for (int i = pos; i < vec.size(); ++i) {
        cout << vec[i] << " ";
    }
    cout << endl;

    //寻找第6个小的元素
    pos = min_select_topk(vec, 0, vec.size() - 1, 6);
    cout << "第topk小的:" << vec[pos] << endl;
    cout << "找小序列 ";
    for (int i = 0; i <= pos; ++i) {
        cout << vec[i] << " ";
    }
    cout << endl;

    cout << "快排序列 ";
    sort(vec.begin(), vec.end());
    for (int v : vec) {
        cout << v << " ";
    }
    cout << endl;
    
    return 0;
}
