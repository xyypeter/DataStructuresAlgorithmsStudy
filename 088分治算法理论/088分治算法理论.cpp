//分治算法理论
//1.算法思想 
//  规模为n的原问题的解无法直接求出,进行问题规模缩减，划分子问题(此处子问题相互独立而且和原问题解的性质是相同的，只是问题规模缩小了)
//  如果子问题的规模仍然不够小，可以进行子问题划分，如此递归的进行下去，直到问题规模足够小，很容易求出其解为止，最后将求出的小规模的
//  问题的解合并为一个更大规模的问题的解，自定向上逐步求出原问题的解。
//  T(n) =                                                    N         
//                                                  /     |       |    \
//                                               T(n/2) T(n/2) T(n/2)  T(n/2)
// 
//2.分治算法适用条件 
//  2.1 原问题的规模缩减到一定的程度就可以容易的解决问题

//  2.4 原问题所分解出的各个子问题是相互独立的，即子问题之间不包含公共的子问题
//      需要注意的是，特征2.4涉及分治算法的效率，如果各个子问题不独立，也就是子问题划分有重合的部分，
//      则分治算法要重复的求解公共子问题的解，此时从算法角度来看，虽然可以使用分治法，但是采用动态规划更好 
//3.示例:二分算法
//                          0 5 24 34 41 58 62 64 67 69 78
//                                 /              \
//                            0 5 24 34 41 | 62 64 67 69 78
//                               / \               / \
//                            0 5   34 41     62 64   69 78
//                              \     \            \   \     
//                               5    41           64   78
//  
// 二分算法核心:
//     int left;
//     int right;
//     int mid=(left+right)/2;
//     
// 分治算法的应用体现:搜索58，原问题1次即可搜索出，但是搜索34无法搜索到，即需要对原问题进行拆分
//

#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>

bool binarySearch(const std::vector<int>& vec, int left, int right, int val) {
    if (left > right) {
        return false;
    }
    int mid = (left + right) / 2;
    if (vec[mid] == val) {
        return true;
    }
    else if (vec[mid] > val) {
        return binarySearch(vec, left, mid - 1, val);
    }
    else {
        return binarySearch(vec, mid + 1, right, val);
    }
}

int main() {
    srand(static_cast<unsigned int>(time(0)));

    std::vector<int> vec;
    for (int i = 0; i < 11; ++i) {
        vec.push_back(rand() % 10);
    }

    std::sort(vec.begin(), vec.end());

    for (int v : vec) {
        std::cout << v << " ";
    }
    std::cout << std::endl;

    bool result = binarySearch(vec, 0, static_cast<int>(vec.size()) - 1, 8);
    std::cout << "result: " << result << std::endl;

    return 0;
}
