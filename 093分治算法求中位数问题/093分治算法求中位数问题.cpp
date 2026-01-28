//如何在O(logn)的时间复杂度内找到两个升序数组的中位数？？？(数据结构与算法中寻找内容，对数时间有两个:二分搜索和二叉搜索树)
//LeetCode代码原题:有两个升序的数组，长度分别是m和n,求两个数组所有元素的中位数是多少？
//中位数概念补充:
// [2,3,4,5]  (n/2+n/(n+1))/2    表示偶数个数升序序列的中位数
// [1,2,3]     n/2               表示奇数个数升序序列的中位数 
// 
//算法思想:
// 
// arr   arr[0]   arr[1]   arr[2] ...  arr[i-1]   arr[i] ...  arr[n]
//                                        \    |   /
//                                         \   |  /
//                                          \  | /
//                                           \ |/
//                                            \/
//                                            /\
//                                           / |\  
//                                          /  | \
//                                         /   |  \
//                                        /    |   \     
// brr   brr[0]   brr[1]   brr[2] ...  brr[i-1]   brr[i] ...  brr[m]
// 
//通过上述例子实现：寻找两个升序数组的第topK个元素？？？？？
//  
// 当满足： arr[i-1] < brr[j] && brr[j-1] < arr[i]  (无论上下，都是左边的元素小于右边的元素)
// [1,3,5,7,9]
// [2,4,6,8,10]
// 
// 若将arr[0]   arr[1]   arr[2] ...  arr[i-1]的个数+brr[0]   brr[1]   brr[2] ...  brr[i-1]的个数==K
// 则会出现，第k个元素的值就是max(arr[i-1],brr[j-1]),依然使用下方例子进行证明
// [1,3,5,7,9]
// [2,4,6,8,10]
// 当元素个数大于k,进行左移，当元素个数小于k,进行右移
// 
//如果在上面两个升序数组中找中位数的话，那么就是找第top k个元素,k就是最中间的那个数字 (m+n+1)/2就是中位数的下标
//     总长度是偶数 （k+(k+1)）/2 = 中位数
//     总长度是奇数  k=中位数
// 经过上述分析，我们可以得出，求解中位数问题可以转为求解第topk个问题
// 
//现在的首要问题是，思考如何找到i和j值？？？？？二分搜索
// int begin=0;
// int end=n;
// int k=(m+n+1)/2;
// 
// begin                                                       end 
// arr   arr[0]   arr[1]   arr[2] ...  arr[i-1]  |  arr[i] ...  arr[n]
//                                               |
// brr   brr[0]   brr[1]   brr[2] ...  brr[i-1]  |  brr[i] ...  brr[m]
// 
// i =（begin+end）/2       j =k-i;     最终满足  上边数组的i+下边数组的j------>i+j=k
// 
// 假如:arr[i-1] < brr[j] && brr[j-1] < arr[i] 则表示满足条件
// 若: arr[i-1] > brr[j]   移动end = i-1   （左移末尾指针继续寻找）
// 若: brr[j-1] > arr[i]   移动begin = i+1 （右移开始指针继续寻找）
// 注意上述移动begin和end都是在第一个数组中发生的
// 
// 左边的值:left=Math,max(arr[i-1],arr[j-1])
// 右边的值:right=Math.min(arr[i],brr[j])
// 
// 总长度是基数 中位数的值=left
// 总长度是偶数 中位数的值=(left+right)/2    
// 
// 时间复杂度 O(log n) 
// 
//

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

double middleValue(vector<int>& nums1, int length1, vector<int>& nums2, int length2) {
    //在短的数组中求解合适的i和j值
	if (length1 > length2) {
		return middleValue(nums2, length2, nums1, length1);
	}
	//考虑数组最短为0
	if (length1 == 0) {
		int k = (length2 - 1) / 2;
		if (length2 % 2 == 0) {
			return (nums2[k] + nums2[k + 1]) * 1.0 / 2;//基数情况下输出中间两个数的均值
		}else {
			return nums2[k];
		}
	}
	//创建需要的变量
	int i = 0;
	int j = 0;
	int begin = 0;
	int end = length1;
	int k = (length1 + length2 + 1) / 2;//两个合并序列的第k个值
	//二分搜索的算法思想，对数时间找到i+j=k
	while (begin <= end) {
		i = (begin + end) / 2;
		j = k - i;
		if (i > 0 && j<length2 && nums1[i - 1]>nums2[j]) {
			end = i - 1;
		}else if (j > 0 && i<length1 && nums2[j - 1]>nums1[i]) {
			begin = i + 1;
		}else {
			break;
		}
	}
	//计算中位数准备参数
	int left = 0;
	if (i == 0) {
		left = nums2[j - 1];
	}else if (j == 0) {
		left = nums1[i - 1];
	}else {
		left = max(nums1[i - 1], nums2[j - 1]);
	}
	int right = 0;
	if (i == length1) {
		right = nums2[j];
	}else if (j == length2) {
		right = nums1[i];
	}else {
		right = min(nums1[i], nums2[j]);
	}

	//计算最终的中位数
	if ((length1 + length2) % 2 == 0) {
		return (left + right) * 1.0 / 2;
	}else {
		return left;
	}
}

int main(){
	//添加随机数序列1
	vector<int> vec1;
	for (int i = 0; i < 11; ++i) {
		vec1.push_back(rand() % 100);
	}
	cout << "原始序列1" << endl;
	for (int v1 : vec1) {
		cout << v1 << " ";
	}
	cout << endl;

	//添加随机数序列2
	vector<int> vec2;
	for (int i = 0; i < 11; ++i) {
		vec2.push_back(rand() % 100);
	}
	cout << "原始序列2" << endl;
	for (int v2 : vec2) {
		cout << v2 << " ";
	}
	cout << endl;
    
	//合并序列1和序列2
	vector<int> vec = vec1;
	for (int v : vec2) {
		vec.push_back(v);
	}
	sort(vec.begin(), vec.end());
	cout << "合并序列" << endl;
	for (int v : vec) {
		cout << v << " ";
	}
	cout << endl;
	//两个序列单独排序寻找中位数
	sort(vec1.begin(), vec1.end());
	sort(vec2.begin(), vec2.end());
	double midval = middleValue(vec1, vec1.size(), vec2, vec2.size());
	cout << "midval:" << midval << endl;
	return 0;
}

