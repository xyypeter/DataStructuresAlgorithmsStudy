//题目:
// 给定一个整数数组nums和一个整数目标值target,请在该数组中找出 和为目标值target的那两个整数，并返回它们的数组下标
//示例:
// 输入:nums=[2,7,11,15] target=9
// 输出:[0,1]
// 解释:因为nums[0]+nums[1]==9,返回[0,1]
//  
#include <iostream>
#include <vector>
#include <unordered_map>
#include <map>
using namespace std;

//核心:逆向思维---------补数
//     1.哈希表存的是“未来需要的数字”（补数），而非当前数字
//     2.当后续遍历到某个数字时，如果它存在于哈希表中，说明它是之前某个数字的补数，配对成功
//     3.时间复杂度 O(n)：仅需一次遍历，哈希表查询和插入均为 O(1)
//
vector<int> twoSum(vector<int>& nums, int target) {
    vector<int> result;             //存储结果的容器
    unordered_map<int, int> num_map;//哈希表，键为补数，值为下标 
    for (int i = 0; i < nums.size(); ++i) {
        if (num_map.find(nums[i]) != num_map.end()) {
            result.push_back(num_map[nums[i]]);//补数的下标
            result.push_back(i);               //当前数的下标
            return result;
        }
        int complement = target - nums[i];//计算当前数的补数，并存入哈希表
        num_map[complement] = i;          //补数的下标    
    }
    return result;
}

vector<int> twoSumTest(vector<int>& nums, int target) {
    vector<int> result;
    unordered_map<int, int> num_map;
    for (int i = 0; i < nums.size(); ++i) {
        if (num_map.find(nums[i]) != num_map.end()) {
            result.push_back(num_map[nums[i]]);//补数的下标
            result.push_back(i);//添加当前下标
            return result;
        }
        //计算补数
        int complement = target - nums[i];
        num_map[complement] = i;
    }
    return result;
}

int main() {
    vector<int> nums1 = { 2,7,11,15 };
    int target1 = 9;
    vector<int> result1 = twoSum(nums1, target1);
    for (int index : result1) {
        cout << index << " ";
    }
    cout << endl;
}
